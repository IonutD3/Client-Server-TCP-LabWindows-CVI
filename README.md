# Client-Server–TCP-LabWindows-CVI — sistem SCADA TCP Client–Server cu regulator PID

# 🇷🇴 Română

### Despre proiect

`Client-Server–TCP-LabWindows-CVI` este o aplicație SCADA realizată în **National Instruments LabWindows/CVI**, împărțită în două executabile: un **Server TCP** și un **Client TCP**.

Codul implementează un sistem de reglare discretă în care comunicarea dintre Client și Server este folosită pentru schimbul referinței, perioadei de eșantionare, comenzii PID și răspunsului procesului.

### Arhitectură

```text
                    TCP
      +------------------------------+
      |                              |
+-----v------+                 +-----v------+
|   Client   |                 |   Server   |
|            |                 |            |
| PID        | ---- comandă -->| model EE   |
| local      |                 | + proces   |
|            |<--- stare ------| + traductor|
+------------+                 +------------+
```

#### Client

Clientul:

- se conectează la Server folosind `ConnectToTCPServer()`;
- primește regimul de lucru, `Te`, referința și valorile `Y_TR` prin callback-ul TCP;
- în regim automat (`var_A_M == 0`) calculează local regulatorul PID discret;
- actualizează graficul cu referința și ieșirea calculată;
- transmite către Server referința, perioada de eșantionare și valorile PID curentă/anterioară;
- în regim manual doar afișează răspunsul procesului primit de la Server.

Fișierele principale sunt în `Client/`.

#### Server

Serverul:

- se înregistrează pe un port TCP folosind `RegisterTCPServer()`;
- acceptă **un singur Client simultan**;
- primește pachetul Clientului prin callback-ul `ServerTCP_INT_Comunicatie()`;
- în regim automat folosește comanda PID transmisă de Client;
- în regim manual folosește direct referința introdusă în interfața Serverului;
- simulează succesiv elementul de execuție, procesul tehnologic și traductorul;
- transmite Clientului starea procesului;
- actualizează animația bazinului în funcție de referință.

Fișierele principale sunt în `Server/`.

### Modelul procesului

Modelul implementat în `Server/07_Elemente_FEEDBACK.h` este format din trei blocuri discrete:

1. **Element de execuție de tip dipol** — `iesire_EE_dipol()`;
2. **Proces tehnologic** — `iesire_Proces()`;
3. **Traductor aperiodic de ordinul întâi** — `iesire_Tr_element_aperiodic()`.

După fiecare pas de eșantionare, `update_param()` memorează valorile necesare pentru următorul pas.

La pornirea aplicației, `Server/01_Initializare_Aplicatie_Server.h` calculează coeficienții discreți folosind perioada `server_Te` și constantele:

- `T1 = 8`;
- `T2 = 5`;
- `T3 = 24`;
- `T_element_aperiodic_TR = 0.5`;
- `T_1_dipol_EE = 2.3`;
- `T_2_dipol_EE = 1.6`.

### Regulatorul PID

Regulatorul este implementat în `Client/07_Elemente_FEEDBACK.h` prin ecuația recurentă:

```text
Y_PID(k) = -a1·Y_PID(k-1) - a2·Y_PID(k-2) + b0·E(k) + b1·E(k-1) + b2·E(k-2)
```

Coeficienții `a1`, `a2`, `b0`, `b1`, `b2` sunt recalculați de `update_pid_vars()` pe baza parametrilor introduși în interfață:

- `Kr` — câștigul regulatorului;
- `Ti` — timpul integral;
- `Td` — timpul derivativ;
- `Alpha` — parametrul folosit în discretizarea regulatorului;
- `Te` — perioada de eșantionare.

Dacă `Ti` este prea mic, codul îl limitează la `0.01` pentru a evita împărțirea la o valoare aproape nulă.

### Protocolul TCP folosit în proiect

Protocolul nu folosește JSON sau un format standardizat. Este un protocol textual compact, bazat pe câmpuri de lățime fixă.

#### Client → Server

Clientul transmite, în această ordine:

| Poziție | Câmp | Variabilă din cod |
|---:|---|---|
| 0 | Referință | `client_Refk` |
| 11 | Perioada de eșantionare | `client_Te` |
| 22 | PID curent | `local_yPIDk` |
| 33 | PID anterior | `local_yPIDk_1` |

Serverul extrage aceste valori în `Server/05_Formatare_TCP_RX_de_la_Client.h` folosind pozițiile `0`, `11`, `22` și `33`.

#### Server → Client

Serverul transmite:

| Poziție | Câmp | Variabilă din cod |
|---:|---|---|
| 0 | Regim automat/manual | `var_A_M` |
| 11 | Perioada de eșantionare | `server_Te` |
| 22 | Referință | `server_Refk` |
| 33 | Răspuns anterior | `Y_TR_k_1` |
| 44 | Răspuns curent | `Y_TR` |

Clientul extrage valorile în `Client/05_Formatare_TCP_RX_de_la_Server.h`.

**Important:** deoarece protocolul se bazează pe poziții fixe, modificarea ordinii sau a lățimii câmpurilor trebuie făcută simultan în codul de transmitere și în codul de recepție.

### Regimurile de lucru

#### Automat — `var_A_M == 0`

- Clientul calculează PID-ul;
- timerul Clientului este activat;
- Serverul primește comanda PID prin TCP;
- Serverul trece comanda prin modelul procesului și al traductorului;
- răspunsul este trimis înapoi Clientului.

#### Manual — `var_A_M == 1`

- timerul Clientului pentru PID este oprit;
- Serverul folosește referința ca intrare a modelului;
- Serverul rulează modelul la perioada `server_Te`;
- Clientul afișează răspunsul primit.

### Interfața SCADA

Fișierele `.uir` sunt resursele interfeței LabWindows/CVI:

- `Client/client.uir`
- `Server/server.uir`

Serverul conține și animația bazinului din `Server/10_Elemente_Schema_Sinoptica.h`. Poziția vizuală a robinetului este aleasă în funcție de intervalul referinței: `<20`, `20–40`, `40–60`, `60–80` și `>=80`.

### Cerințe

Pentru compilare este necesar un mediu **National Instruments LabWindows/CVI** compatibil cu proiectul original. Configurația proiectului a fost generată în CVI 2020 și folosește biblioteca TCP, interfața UIR și bibliotecile standard CVI.

Repository-ul nu include executabilele sau directoarele `Debug` generate de CVI.

### Pornire

1. Deschide proiectul Server din `Server/` in **NI LabWindows/CVI**.
2. Compilează și pornește Serverul.
3. Alege portul TCP, de exemplu `10000`.
4. Deschide proiectul Client din `Client/` in **NI LabWindows/CVI**.
5. Pornește Clientul și introdu adresa IP/numele Serverului și același port.
6. După conectare, configurează `Te`, referința și parametrii PID din interfața Clientului.
7. Folosește regimul automat sau manual pentru a observa răspunsul procesului pe grafic.

### Structura proiectului

```text
Client-Server–TCP-LabWindows-CVI/
├── Client/
│   ├── client.c
│   ├── client.h
│   ├── 00_Variabile_Globale_Client.h
│   ├── 01_Initializare_Aplicatie_Client.h
│   ├── 02_Functii_Utilitare_Client.h
│   ├── 04_Formatare_Transmisie_TCP_TX_catre_Server.h
│   ├── 05_Formatare_TCP_RX_de_la_Server.h
│   ├── 06_receptie_TCP_INT_de_la_Server.h
│   ├── 07_Elemente_FEEDBACK.h
│   └── 11_Elemente_Schema_Sinoptica.h
│
├── Server/
│   ├── server.c
│   ├── server.h
│   ├── 00_Variabile_Globale_Server.h
│   ├── 01_Initializare_Aplicatie_Server.h
│   ├── 02_Functii_Utilitare_Server.h
│   ├── 04_Formatare_Transmisie_TCP_TX_catre_Client.h
│   ├── 05_Formatare_TCP_RX_de_la_Client.h
│   ├── 06_receptie_TCP_INT_de_la_client.h
│   ├── 07_Elemente_FEEDBACK.h
│   └── 10_Elemente_Schema_Sinoptica.h
│
├── ui/
│   ├── client.uir
│   └── server.uir
│
├── Desene/
│   ├── R_deschis.png
│   ├── R_inchis.png
│   ├── R_inchis_1_2.png
│   ├── R_inchis_1_3.png
│   └── R_inchis_2_3.png
│
└── README.md
```

---
# 🇬🇧 English

### About the project

`Client-Server–TCP-LabWindows-CVI` is a **National Instruments LabWindows/CVI** SCADA application split into two executables: a **TCP Server** and a **TCP Client**.

The implementation is a discrete control system in which the Client and Server exchange the reference, sampling period, PID command and process response over TCP.

### Architecture

```text
                    TCP
      +------------------------------+
      |                              |
+-----v------+                 +-----v------+
|   Client   |                 |   Server   |
|            |                 |            |
| local PID  | ---- command -->| actuator   |
| controller |                 | + process  |
|            |<--- state ------| + sensor   |
+------------+                 +------------+
```

#### Client

The Client:

- connects to the Server with `ConnectToTCPServer()`;
- receives operating mode, `Te`, reference and `Y_TR` values through the TCP callback;
- calculates the discrete PID locally in automatic mode (`var_A_M == 0`);
- plots the reference and calculated response;
- sends the reference, sampling period and current/previous PID values to the Server;
- in manual mode, displays the process response received from the Server.

The main Client sources are under `Client/`.

#### Server

The Server:

- registers a TCP listener with `RegisterTCPServer()`;
- accepts **one Client connection at a time**;
- receives Client packets through `ServerTCP_INT_Comunicatie()`;
- uses the PID command received from the Client in automatic mode;
- uses the reference entered in the Server UI in manual mode;
- simulates the actuator, technological process and sensor in sequence;
- sends the process state back to the Client;
- updates the tank animation according to the reference value.

The main Server sources are under `Server/`.

### Process model

`Server/07_Elemente_FEEDBACK.h` implements three discrete blocks:

1. **Dipole-type actuator** — `iesire_EE_dipol()`;
2. **Technological process** — `iesire_Proces()`;
3. **First-order aperiodic sensor** — `iesire_Tr_element_aperiodic()`.

`update_param()` stores the current states for the next sampling step.

At application startup, `Server/01_Initializare_Aplicatie_Server.h` computes the discrete coefficients from `server_Te` and the following constants:

- `T1 = 8`;
- `T2 = 5`;
- `T3 = 24`;
- `T_element_aperiodic_TR = 0.5`;
- `T_1_dipol_EE = 2.3`;
- `T_2_dipol_EE = 1.6`.

### PID controller

The PID controller is implemented in `Client/07_Elemente_FEEDBACK.h` using the recurrence:

```text
Y_PID(k) = -a1·Y_PID(k-1) - a2·Y_PID(k-2)
           + b0·E(k) + b1·E(k-1) + b2·E(k-2)
```

`update_pid_vars()` calculates `a1`, `a2`, `b0`, `b1` and `b2` from the UI parameters:

- `Kr` — controller gain;
- `Ti` — integral time;
- `Td` — derivative time;
- `Alpha` — parameter used by the controller discretization;
- `Te` — sampling period.

If `Ti` is too small, the code clamps it to `0.01` to avoid division by a value close to zero.

### TCP protocol used by this repository

The protocol is not JSON or another standard serialization format. It is a compact textual protocol based on fixed-width fields.

#### Client → Server

The Client sends these fields in order:

| Position | Field | Code variable |
|---:|---|---|
| 0 | Reference | `client_Refk` |
| 11 | Sampling period | `client_Te` |
| 22 | Current PID output | `local_yPIDk` |
| 33 | Previous PID output | `local_yPIDk_1` |

The Server parses them at offsets `0`, `11`, `22` and `33` in `Server/05_Formatare_TCP_RX_de_la_Client.h`.

#### Server → Client

The Server sends:

| Position | Field | Code variable |
|---:|---|---|
| 0 | Automatic/manual mode | `var_A_M` |
| 11 | Sampling period | `server_Te` |
| 22 | Reference | `server_Refk` |
| 33 | Previous response | `Y_TR_k_1` |
| 44 | Current response | `Y_TR` |

The Client parses them in `Client/05_Formatare_TCP_RX_de_la_Server.h`.

**Important:** because this protocol relies on fixed positions, any change to field order or field width must be applied to both transmission and reception code.

### Operating modes

#### Automatic — `var_A_M == 0`

- the Client calculates the PID;
- the Client sampling timer is enabled;
- the Server receives the PID command over TCP;
- the Server passes the command through the process and sensor model;
- the response is sent back to the Client.

#### Manual — `var_A_M == 1`

- the Client PID timer is disabled;
- the Server uses the reference as the model input;
- the Server runs the model at `server_Te`;
- the Client displays the received response.

### SCADA interface

The `.uir` files are the LabWindows/CVI interface resources:

- `Client/client.uir`
- `Server/server.uir`

The Server also contains the tank animation implemented in `Server/10_Elemente_Schema_Sinoptica.h`. The displayed valve position is selected according to the reference ranges `<20`, `20–40`, `40–60`, `60–80` and `>=80`.

### Requirements

Building the project requires a **National Instruments LabWindows/CVI** environment compatible with the original project. The project configuration was generated with CVI 2020 and uses the CVI TCP library, UIR resources and standard CVI libraries.

Compiled executables and CVI `Debug` build directories are intentionally not committed.

### Running

1. Open `Server/` in **NI LabWindows/CVI**.
2. Build and start the Server.
3. Select a TCP port, for example `10000`.
4. Open `Client/` in **NI LabWindows/CVI**.
5. Start the Client and enter the Server IP/hostname and the same port.
6. After connecting, configure `Te`, the reference and the PID parameters in the Client UI.
7. Select automatic or manual mode and observe the process response on the graph.

### Project structure

```text
Client-Server–TCP-LabWindows-CVI/
├── Client/
│   ├── client.c
│   ├── client.h
│   ├── 00_Variabile_Globale_Client.h
│   ├── 01_Initializare_Aplicatie_Client.h
│   ├── 02_Functii_Utilitare_Client.h
│   ├── 04_Formatare_Transmisie_TCP_TX_catre_Server.h
│   ├── 05_Formatare_TCP_RX_de_la_Server.h
│   ├── 06_receptie_TCP_INT_de_la_Server.h
│   ├── 07_Elemente_FEEDBACK.h
│   └── 11_Elemente_Schema_Sinoptica.h
│
├── Server/
│   ├── server.c
│   ├── server.h
│   ├── 00_Variabile_Globale_Server.h
│   ├── 01_Initializare_Aplicatie_Server.h
│   ├── 02_Functii_Utilitare_Server.h
│   ├── 04_Formatare_Transmisie_TCP_TX_catre_Client.h
│   ├── 05_Formatare_TCP_RX_de_la_Client.h
│   ├── 06_receptie_TCP_INT_de_la_client.h
│   ├── 07_Elemente_FEEDBACK.h
│   └── 10_Elemente_Schema_Sinoptica.h
│
├── ui/
│   ├── client.uir
│   └── server.uir
│
├── Desene/
│   ├── R_deschis.png
│   ├── R_inchis.png
│   ├── R_inchis_1_2.png
│   ├── R_inchis_1_3.png
│   └── R_inchis_2_3.png
│
└── README.md
```

---

## 👤 Autor / Author

**IonutD**
