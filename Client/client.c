/* Aplicatia Client pentru sistemul SCADA Client-Server. */
#include <formatio.h>
#include <cvirte.h>
#include <stdio.h>
#include <stdlib.h>
#include <tcpsupp.h>
#include <string.h>
#include <utility.h>
#include <userint.h>
#include "client.h"

/* Trateaza erorile TCP si sare la sectiunea de eliberare a resurselor. */
#define tcpChk(f) if ((g_TCPError = (f)) < 0) { ReportTCPError(); goto Done; } else

/* Componentele aplicatiei sunt pastrate in fisiere separate pentru lizibilitate. */
#include "00_Variabile_Globale_Client.h"
#include "01_Initializare_Aplicatie_Client.h"
#include "02_Functii_Utilitare_Client.h"
#include "04_Formatare_Transmisie_TCP_TX_catre_Server.h"
#include "05_Formatare_TCP_RX_de_la_Server.h"
#include "06_receptie_TCP_INT_de_la_Server.h"
#include "07_Elemente_FEEDBACK.h"

int send_to_Server();
/* Porneste Clientul, incarca interfata si stabileste conexiunea TCP. */
int main(int argc, char *argv[])
{
    int portNum;
    char tempBuf[256] = {0};
    char portNumStr[32] = {0};

    if (InitCVIRTE(0, argv, 0) == 0)
        return -1;

    if ((g_hmainPanel = LoadPanel(0, "client.uir", MAINPNL)) < 0)
        goto Done;

    DisableBreakOnLibraryErrors();

    PromptPopup("Numele Serverului?",
                 "Introdu numele sau adresa IP a calculatorului pe care ruleaza Serverul.\n\n"
                 "Exemplu: abc.xyz.com",
                 tempBuf, 255);

    PromptPopup("Portul Serverului?",
                 "Introdu portul TCP folosit de Server.\n\nExemplu: 10000",
                 portNumStr, 31);
    portNum = atoi(portNumStr);

    SetWaitCursor(1);
    if (ConnectToTCPServer(&g_hconversation, portNum, tempBuf, ClientTCP_INT_Comunicatie, NULL, 5000) < 0)
        MessagePopup("Client TCP", "Conectarea la Server a esuat!");
    else
    {
        SetWaitCursor(0);
        g_connected = 1;

        SetCtrlVal(g_hmainPanel, MAINPNL_CONNECTED, 1);
        if (GetTCPHostAddr(tempBuf, 256) >= 0)
            SetCtrlVal(g_hmainPanel, MAINPNL_CLIENT_IP, tempBuf);
        if (GetTCPHostName(tempBuf, 256) >= 0)
            SetCtrlVal(g_hmainPanel, MAINPNL_CLIENT_NAME, tempBuf);

        tcpChk(GetTCPPeerAddr(g_hconversation, tempBuf, 256));
        SetCtrlVal(g_hmainPanel, MAINPNL_SERVER_IP, tempBuf);
        tcpChk(GetTCPPeerName(g_hconversation, tempBuf, 256));
        SetCtrlVal(g_hmainPanel, MAINPNL_SERVER_NAME, tempBuf);

        DisplayPanel(g_hmainPanel);
        SetActiveCtrl(g_hmainPanel, MAINPNL_STRING);
        RunUserInterface();
    }

Done:
    if (g_connected)
        DisconnectFromTCPServer(g_hconversation);

    DiscardPanel(g_hmainPanel);
    CloseCVIRTE();

    return 0;
}

/*
 * Timerul Clientului este activ in regim automat.
 * La fiecare tick se calculeaza PID-ul, se afiseaza referinta si raspunsul,
 * apoi se transmite comanda catre Server.
 */
int CVICALLBACK esantionare_Client(int panel, int control, int event,
                                   void *callbackData, int eventData1, int eventData2)
{
    switch (event)
    {
        case EVENT_TIMER_TICK:
            if (var_A_M == 0)
            {
                GetCtrlVal(g_hmainPanel, MAINPNL_AUTOMAT_MANUAL, &var_A_M);
                GetCtrlVal(g_hmainPanel, MAINPNL_TE, &client_Te);
                GetCtrlVal(g_hmainPanel, MAINPNL_REFERINTA, &client_Refk);

                update_pid_vars();

                // Afisare Referinta
                uk = client_Refk;
                E = uk - Y_TR_k_1;
                /* Calculeaza iesirea PID si o pastreaza pentru transmisie. */
                Y_PID=iesire_PID(E);
		local_yPIDk=-a1*local_yPIDk_1 -a2* local_yPIDk_2 +b0*E +b1*E_k_1 + b2*E_k_2;

                PlotLine(g_hmainPanel, MAINPNL_GRAPH, tk_1, uk_1, tk, uk, VAL_BLUE);
                //Afisare raspuns proces
                PlotLine(g_hmainPanel, MAINPNL_GRAPH, tk_1, local_yPIDk_1, tk, local_yPIDk, VAL_RED);

                transmisie_catre_server();

                local_yPIDk_2 = local_yPIDk_1;
                local_yPIDk_1 = local_yPIDk;
                Y_PID_k_2 = Y_PID_k_1;
                Y_PID_k_1 = Y_PID;
                E_k_2 = E_k_1;
                E_k_1 = E;
                uk_2 = uk_1;
                uk_1 = uk;
                tk_1 = tk;
                tk = tk + client_Te;
            }
            break;
    }

    return 0;
}
