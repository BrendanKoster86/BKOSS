void bkoss_setup() {
  // put your setup code here, to run once:
  pinMode(MOSI, OUTPUT);
  pinMode(MISO, INPUT);
  pinMode(ID, INPUT);
  pinMode(PCK, OUTPUT);
  pinMode(SCK, OUTPUT);

  #if BKOSSV == 3217
    pinMode(ACCU_V_READ, OUTPUT);
    pinMode(ACCU1, INPUT);
    pinMode(ACCU2, INPUT);
    pinMode(ACCU3, INPUT);
  #endif

  baud_rate = 9600;
  
  s_delay = 2;
  p_delay = 10;
  r_delay = 50;
  io_timeout = 10;

  Serial.begin(baud_rate);
  Serial.println("Hallo");
}


void bkoss_loop() {
  // Als we slapen, wacht tot UART iets ontvangt
  if (sleeping) {
    if (Serial.available()) {
      // ontvang de wake-up string
      String wake_cmd = Serial.readStringUntil('\n');
      wake_cmd.trim();
      if (wake_cmd.endsWith("WAKKER")) {
        Serial.println("GEREED");
        sleeping = false;
      }
    }
    return; // niets anders doen tijdens slapen
  }

  if (Serial.available()) {
    command = Serial.readStringUntil('\n');
    command.trim();
    
    if (command.equals("IOD")) {
      cmd_io(ID);
    } else if (command.equals("IO")) {
      cmd_io(MISO);
    #if BKOSSV == 3217
    } else if (command.substring(0, 4) == "ACCU" ){
      accu_commands(rest_command(command, 4));
    #endif
    } else if (command.substring(0, 2) == "AT" ){
      at_commands(rest_command(command, 2));
    } else if (command == "?") {
      at_commands(command);
    }

  }
  delay(50);
}


void slag_pck(){
  delay(p_delay);
  digitalWrite(PCK, LOW);
  delay(p_delay);
  digitalWrite(PCK, HIGH);
  delay(p_delay);
}
void io_Serial(bool out_command, int read_pin){
  digitalWrite(SCK, LOW);
  delay(s_delay);
  digitalWrite(MOSI, out_command);
  Serial.print(digitalRead(read_pin));
  delay(s_delay);
  digitalWrite(SCK, HIGH);
  delay(s_delay);
}


void cmd_io(int in_pin){
  /* Deze functie leest uit de waarden (0 opf 1) gegeven naar IOD
   * Die worden uitgestuurd via de DO pin
   * De waarde die binnenkomt over de ID pint wordt terug geprint
   * Bij '\n' en starten van dit script wordt de paralelle klok geslagen
   */
  bool act = true;
  char input_char;
  slag_pck();
  unsigned long time_limit = millis() + (io_timeout * 1000);
  while (act) {
    if (Serial.available()){
      input_char = Serial.read();
      if (input_char == '0'){
        io_Serial(LOW, in_pin);
      } else if (input_char == '1'){
        io_Serial(HIGH, in_pin);
      } else if (input_char == '\n' || input_char == '\r'){
        act = false;
      } else if (millis() > time_limit){
        // Serial.print("TIMEOUT");
        act = false;
      }
    } else {
      delay(50);
    }
  }
  Serial.println('\n');
  slag_pck();
}


String rest_command(String input_string, int vergeet){
  String uitvoer = input_string.substring(vergeet);
  uitvoer.trim();
  return uitvoer;
}


void at_commands(String opdracht){
  /* Opdrachten die kunnen worden gegeven als AT command waarbij het volgende gebeurd
   * LETOP, Dit is nog in ontwikkeling
   * 
   * ?     Geeft de gehele naam van deze module terug inclusief 
   * S?    Geeft enkel het BKOSS type terug
   * V?    Geeft enkel het versienummer terug
   * BAUD  Geeft je met ? de huidige baudrate en met = de mogelijkheid de baudrate in te stellen tot een reset
   */
  
  if (opdracht == "?"){
    Serial.print("BKOS Serial ");
    Serial.print(BKOSSV);
    Serial.print(" V ");
    Serial.println(VERSIE);
  } else if (opdracht == "S?"){
    Serial.println(BKOSSV);
  } else if (opdracht == "V?"){
    Serial.println(VERSIE);
  } else if (opdracht == "SLAAP"){
    Serial.println(VERSIE);
  } else if (opdracht.substring(0, 4) == "BAUD"){
    buad_commands(rest_command(opdracht, 4));
  } else if (opdracht.substring(0, 7) == "TIMEOUT"){
    timeout_commands(rest_command(opdracht, 7));
  }
}


#if BKOSSV == 3217
  void accu_commands(String opdracht){
    /* Accu commando's en hun reactie
    * I  :  Zet de mosfet open om de accu waarden te lezen
    * O  :  Zet de mosfets dicht om zodat er geen stroom verloren gaat door de spannings verdeler
    *
    * 1  :  Lees de waarde uit van accu 1 en geef deze terug
    * 2  :  Lees de waarde uit van accu 2 en geef deze terug
    * 3  :  Lees de waarde uit van accu 3 en geef deze terug
    */
    String dracht = opdracht;
    if (opdracht == "I"){
      digitalWrite(ACCU_V_READ, HIGH);
    } else if (opdracht == "O"){
      digitalWrite(ACCU_V_READ, LOW);
    
    } else if (opdracht == "1"){
      Serial.println(analogRead(ACCU1));
    } else if (opdracht == "2"){
      Serial.println(analogRead(ACCU2));
    } else if (opdracht == "3"){
      Serial.println(analogRead(ACCU3));
    }
  }
#endif


void buad_commands(String opdracht){
  /* Baud commando's en hun reactie
   * ?  :  Geeft terug op welke snelheid de baud is insgesteld
   * =  :  Geeft je de mogelijkheid om de snelheid aan ta passen. Dit werkt tot een reset
   */
  String dracht = opdracht;
  if (opdracht == "?"){
    Serial.print(baud_rate);
  } else if (opdracht.substring(0, 1) == "="){
    int nw_rate = rest_command(opdracht, 1).toInt();
    Serial.print("AT BAUD will be set to ");
    Serial.println(nw_rate);
    baud_rate = nw_rate;
    Serial.end();
    Serial.begin(baud_rate);
    Serial.print("AT BUAD => ");
    Serial.print(baud_rate);
  }
}


void timeout_commands(String opdracht){
  /* Baud commando's en hun reactie
   * ?  :  Geeft terug op welke snelheid de baud is insgesteld
   * =  :  Geeft je de mogelijkheid om de snelheid aan ta passen. Dit werkt tot een reset
   */
  String dracht = opdracht;
  if (opdracht == "?"){
    Serial.print(io_timeout);
  } else if (opdracht.substring(0, 1) == "="){
    int nw_timeout = rest_command(opdracht, 1).toInt();
    io_timeout = nw_timeout;
    Serial.print("AT TIMEOUT => ");
    Serial.print(io_timeout);
  }
}

void goToSleep() {
  sleeping = true;
  Serial.flush(); // wacht tot alles verzonden is

  // Standby mode instellen
  set_sleep_mode(SLEEP_MODE_STANDBY);  
  sleep_enable();

  // Wacht tot een byte op UART binnenkomt
  sleep_cpu();  // MCU gaat slapen

  sleep_disable(); // MCU is wakker
  // direct eerste byte lezen (kan gemist worden)
  if (Serial.available()) {
    Serial.println("gaap...");  // eerste signaal ontvangen
    delay(10);                  // kort moment om UART klaar te zetten
    String wake_cmd = Serial.readStringUntil('\n');
    wake_cmd.trim();
    if (wake_cmd.endsWith("WAKKER")) {
      Serial.println("LETS GO"); // correct wakker
    } else {
      Serial.println("zzz...");   // verkeerd wake-signaal
      goToSleep();                // direct weer slapen
      return;
    }
  } else {
    Serial.println("zzz..."); // onverwachte wake
    goToSleep();
    return;
  }

  sleeping = false; // MCU kan nu normaal verder
}