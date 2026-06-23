# Batteriemonitoring mit Arduino

## 1. Ziel des Projekts

Ziel ist die Entwicklung eines Arduino-basierten Batteriemonitorings.

## 2. Nachrichten

### Message: parameter_input_request

**Comment:** Dies ist eine Nachricht vom seriellen Monitor zum Arduino. Nach Erhalt eines *parameter input* wird dem Arduino ein oder mehrere Parameter der angeschlossenen Batterie gegeben.

| Parameter | Type | Constraints | Comment |
|-----------|------|-------------|---------|
| TYP | Ganze Zahl | [0, 5] | Identifikationsnummer des Batterietyps der angeschlossenen Batterie. Auf eine alternative Identifikation der Batterie über einen Namen (z. B. „Li-Ion“) wird verzichtet. Die ganzen Zahlen sind jeweils einem bestimmten Batterietyp zugeordnet. |
| U_N | Ganze Zahl | [0, 10000] | Nennspannung der angeschlossenen Batterie in Volt. |
| Q_N | Ganze Zahl | [0, 10000] | Nennkapazität der Batterie in Amperestunden. Wird z. B. für die SOC-Berechnung benötigt. |
| n | Ganze Zahl | [0, 1000] | Anzahl der in Reihe geschalteten Zellen. Wichtig zur Plausibilitätsprüfung der Batteriespannung. |
| R_i | Ganze Zahl | [0, 1000] | Innenwiderstand der Batterie. Kann für Spannungsabfall, Verlustleistung und Alterungsabschätzung genutzt werden. |

### Message: parameter_input_response

**Comment:** Dies ist eine Nachricht vom Arduino zum seriellen Monitor. Nach Erhalt eines `parameter_input_request` bestätigt der Arduino, ob die übergebenen Batterieparameter erfolgreich übernommen wurden.

| Parameter | Type | Constraints | Comment |
|-----------|------|-------------|---------|
| STATUS | Ganze Zahl | [0, 1] | Gibt an, ob die Parametereingabe erfolgreich war. 0 = fehlerhaft, 1 = erfolgreich. |
| ERROR_CODE | Ganze Zahl | [0, 5] | Fehlercode der Parametereingabe. 0 = kein Fehler, 1 = ungültiger Batterietyp, 2 = ungültige Nennspannung, 3 = ungültige Nennkapazität, 4 = ungültige Zellanzahl, 5 = ungültiger Innenwiderstand. |
---


### Message: monitoring_request

**Comment:** Dies ist eine Nachricht vom seriellen Monitor zum Arduino. Nach Erhalt eines `monitoring_request` sendet der Arduino entweder den aktuellen Wert eines Parameters oder startet bzw. aktualisiert eine zyklische Überwachung der Batteriespannung.

| Parameter | Type | Constraints | Comment |
|-----------|------|-------------|---------|
| MODE | Ganze Zahl | [0, 2] | Betriebsmodus. 0 = einmalige Parameterabfrage, 1 = zyklisches Monitoring, 2 = Monitoring stoppen. |
| PARAMETER_IDENTIFIER | Zeichen | [-] + [A-Z] | Identifikator des abzufragenden Parameters. Wird nur verwendet, wenn MODE = 0. |
| INTERVAL | Ganze Zahl | [1, 60] | Zeitintervall zwischen zwei Messungen in Sekunden. Wird nur verwendet, wenn MODE = 1. |
| DURATION | Ganze Zahl | [0, 1800] | Gesamtdauer der Überwachung in Sekunden. Wert 0 bedeutet unbegrenzte Überwachung bis zum Empfang eines Stop-Befehls. Wird nur verwendet, wenn MODE = 1. |



### Message: monitoring_response

**Comment:** Dies ist eine Nachricht vom Arduino zum seriellen Monitor. Die Nachricht enthält entweder den Wert eines angeforderten Parameters oder einen Messwert aus dem aktiven Monitoring.

| Parameter | Type | Constraints | Comment |
|-----------|------|-------------|---------|
| MODE | Ganze Zahl | [0, 1] | Antworttyp. 0 = Parameterantwort, 1 = Monitoringwert. |
| PARAMETER_IDENTIFIER | Zeichen | [-] + [A-Z] | Identifikator des zurückgegebenen Parameters. Wird nur verwendet, wenn MODE = 0. |
| VALUE | Ganze Zahl | abhängig vom Parameter | Aktueller Wert des angeforderten Parameters. Wird nur verwendet, wenn MODE = 0. |
| VOLTAGE | Fließkommazahl | [0.0, 20.0] | Gemessene Batteriespannung in Volt. Wird nur verwendet, wenn MODE = 1. |
| TIMESTAMP | Ganze Zahl | > 0 | Zeitstempel der Messung in Millisekunden. Wird nur verwendet, wenn MODE = 1. |
---


## Transfersysntax

```text
<Message> ::= <ParameterInputRequest>
            | <ParameterInputResponse>
            | <MonitoringRequest>
            | <MonitoringResponse>
            | <MonitoringOff>

<ParameterInputRequest> ::=
  <START_CHARACTER>'PIN'<space><typ><space><u_n><space><q_n><space><n><space><r_i><STOP_CHARACTER>

<ParameterInputResponse> ::=
  <START_CHARACTER>'PIRES'<space><status><space><errorCode><STOP_CHARACTER>

<MonitoringRequest> ::=
  <START_CHARACTER>'MREQ'<space><mode><space><monitoringRequestPayload><STOP_CHARACTER>

<MonitoringRequestPayload> ::=
    <parameterIdentifier>
  | <interval><space><duration>

<MonitoringResponse> ::=
  <START_CHARACTER>'MRES'<space><mode><space><monitoringResponsePayload><STOP_CHARACTER>

<MonitoringResponsePayload> ::=
    <parameterIdentifier><space><value>
  | <voltage><space><timestamp>

<MonitoringOff> ::=
  <START_CHARACTER>'MOFF'<STOP_CHARACTER>

<START_CHARACTER> ::= '#'
<STOP_CHARACTER> ::= '!'
<space> ::= ' '

<typ> ::= <integerFrom0To5>
<u_n> ::= <integerFrom0To10000>
<q_n> ::= <integerFrom0To10000>
<n> ::= <integerFrom0To1000>
<r_i> ::= <integerFrom0To1000>

<status> ::= '0' | '1'
<errorCode> ::= <integerFrom0To5>

<mode> ::= '0' | '1'

<parameterIdentifier> ::= 'TYP'
                        | 'U_N'
                        | 'Q_N'
                        | 'n'
                        | 'R_i'

<interval> ::= <integerFrom1To60>
<duration> ::= <integerFrom0To1800>

<value> ::= <unsignedInteger>
<voltage> ::= <decimalFrom0To20>
<timestamp> ::= <positiveInteger>

<unsignedInteger> ::= '0'
                    | <positiveInteger>

<positiveInteger> ::= <digitExceptZero>
                    | <digitExceptZero><digits>

<digits> ::= <digit>
           | <digit><digits>

<digit> ::= '0' | '1' | '2' | '3' | '4' | '5' | '6' | '7' | '8' | '9'

<digitExceptZero> ::= '1' | '2' | '3' | '4' | '5' | '6' | '7' | '8' | '9'

<integerFrom0To5> ::= '0' | '1' | '2' | '3' | '4' | '5'

<integerFrom0To1000> ::= <unsignedInteger>

<integerFrom0To10000> ::= <unsignedInteger>

<integerFrom1To60> ::= <positiveInteger>

<integerFrom0To1800> ::= <unsignedInteger>

<decimalFrom0To20> ::= <unsignedInteger>
                     | <unsignedInteger>'.'<digits>
```