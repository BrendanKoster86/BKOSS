BKOSS is de seriele brug tussen een BKOS boordcomputer zonder UTP en de boordcomputer randapparatuur in de boot.

BKOSS1616 is voor de ATtiny 1616 microcontroller en is voor de kleine externe brug met enkel de basis elementen:
ATtiny 1616, JST 1.25 connector, UTP connector 74HC14 IC en een buck converter.
De eerste versie (tot op heden enige geproduceerde) werkt enkel op de CYD en niet op grotere schermen vanwege een enkele buck converter

BKOSS3217 is wat uitgebreider. Dezelfde basis als 1616, maar dan op een grotere printplaat om in dezelfde behuizing
te stoppen als een groot ESP32 display. Hierop zijn alle pinnen (veel nog zonder doel) uitgebroken om later extra functies toe te kunnen voegen.
Ook zijn er 3 voltage verdelers aanwezig om de spanning van 3 accu's te kunnen meten

In de hoofdmap staan een aantal parameters aangegeven zoals welke pinnen worden gebruikt en welke BKOSSV (1616 of 3217).
Hier staan ook setup() en loop() welk beide een directe verwijzing zijn naar bkoss_setup() en bkoss_loop()

In BKOSS.h staan de globale parameters benoemd en worden ook bkoss_setup() en bkoss_loop() aangehaald om te kunnen gebruiken.

In BKOSS.ino staat de werkelijke code voor BKOSS. Een aantal functies zijn expliciet voor BKOSS3217 en staan zodoende voorwaardelijk.
Doel van het zo plaatsen is dat de werkelijke software voor 1616 en 3217 gelijk is en ook gelijk werkt voor BKOS zelf.

Het basis idee is dat BKOS met Serial.println() opdrachten geeft aan BKOSS en BKOSS weer op diezelfde manier antwoord.

De opdrachten die kunnen worden gegeven zijn:
?             : Directe verwijzing naar 'AT ?'
IO            : Laten weten dat je een IO opdracht gaat geven. Gevolgd door een reeks van 1 en 0 die afgesloten wordt met '\n'. Je krijgt de input terug als reeks met 1 en 0
IOD           : Laten weten dat je een detectie wilt doen. Gevolgd door een reeks van (1 en) 0 die wordt afgesloten met '\n'. Je krijgt de id waarde terug als reeks met 1 en 0
ACCU I        : Maak het mogelijk om de voltage van de accus uit te lezen (dit kost mogelijk wat stroom)
ACCU O        : Maak het niet meer mogelijk om accu voltages uit te lezen (dit om stroom te besparen)
ACCU 1        : Krijg de analogRead waarde terug van accu 1
ACCU 2        : Krijg de analogRead waarde terug van accu 2
ACCU 3        : Krijg de analogRead waarde terug van accu 3
AT ?          : Krijg de compleet uitgeschreven versie terug van de huidige BKOS
AT S?         : Krijg het type BKOSS terug (1616 of 3217)
AT V?         : Krijg enkel het versienummer terug

AT BAUD       : De baudrate. Vraag om de huidige met '?' of stel een nieuwe in met '=...'
AT TIMEOUT    : De timeout in seconde voor IO opdrachten. Vraag om de huidige met '?' of stel een nieuwe in met '=...'

release notes:
0.4
Slaap modus toegevoegd (of in elk geval een eerste poging tot)

0.3
Compleet nieuwe versie met daarin de volgende commando's:
'?', 'IO', 'IOD', 'ACCU I', 'ACCU O', 'ACCU 1', 'ACCU 2', 'ACCU 3', 'AT ?', 'AT BAUD ?' en 'AT BAUD = ...'