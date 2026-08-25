/* Aplicatia Server pentru sistemul SCADA Client-Server. */
#include <formatio.h>
#include <cvirte.h>
#include <stdio.h>
#include <stdlib.h>
#include <tcpsupp.h>
#include <string.h>
#include <utility.h>
#include <userint.h>
#include "server.h"

/* Trateaza erorile TCP si sare la sectiunea de eliberare a resurselor. */
#define tcpChk(f) if ((g_TCPError = (f)) < 0) { ReportTCPError(); goto Done; } else

/* Componentele aplicatiei sunt grupate pe responsabilitati. */
#include "00_Variabile_Globale_Server.h"
#include "01_Initializare_Aplicatie_Server.h"
#include "02_Functii_Utilitare_Server.h"
#include "04_Formatare_Transmisie_TCP_TX_catre_Client.h"
#include "05_Formatare_TCP_RX_de_la_Client.h"
#include "06_receptie_TCP_INT_de_la_client.h"
#include "07_Elemente_FEEDBACK.h"
#include "10_Elemente_Schema_Sinoptica.h"

/* Porneste Serverul TCP si afiseaza interfata de monitorizare. */
int main(int argc, char *argv[])
{
    int portNum;
    char tempBuf[256] = {0};
    int registered = 0;

    if (InitCVIRTE(0, argv, 0) == 0)
        return -1;

    if ((g_hmainPanel = LoadPanel(0, "server.uir", MAINPNL)) < 0)
        return -1;

    conectare_Client = 0;
    DisableBreakOnLibraryErrors();

    PromptPopup("Portul Serverului?",
                 "Introdu portul TCP pe care va asculta Serverul.\n\n"
                 "Exemplu: 10000",
                 tempBuf, 31);
    portNum = atoi(tempBuf);

    SetWaitCursor(1);
    if (RegisterTCPServer(portNum, ServerTCP_INT_Comunicatie, 0) < 0)
        MessagePopup("Server TCP", "Inregistrarea Serverului a esuat!");
    else
    {
        registered = 1;
        SetWaitCursor(0);

        SetCtrlVal(g_hmainPanel, MAINPNL_ONLINE, 1);
        if (GetTCPHostAddr(tempBuf, 256) >= 0)
            SetCtrlVal(g_hmainPanel, MAINPNL_SERVER_IP, tempBuf);
        if (GetTCPHostName(tempBuf, 256) >= 0)
            SetCtrlVal(g_hmainPanel, MAINPNL_SERVER_NAME, tempBuf);

        SetCtrlAttribute(g_hmainPanel, MAINPNL_STRING, ATTR_DIMMED, 1);
        SetCtrlVal(g_hmainPanel, MAINPNL_CONNECTED, 0);

        DisplayPanel(g_hmainPanel);
        SetActiveCtrl(g_hmainPanel, MAINPNL_STRING);
        RunUserInterface();
    }

    if (registered)
        UnregisterTCPServer(portNum);

    DiscardPanel(g_hmainPanel);
    CloseCVIRTE();

    return 0;
}

/*
 * Timerul Serverului ruleaza modelul procesului in regim manual.
 * In regim automat, calculul este declansat de pachetele Clientului.
 */
int CVICALLBACK esantionare_Server(int panel, int control, int event,
                                   void *callbackData, int eventData1, int eventData2)
{
	
	switch (event)
	{
	case EVENT_TIMER_TICK:
	if (var_A_M==1)
	{

        GetCtrlVal(g_hmainPanel, MAINPNL_AUTOMAT_MANUAL, &var_A_M);
        GetCtrlVal(g_hmainPanel, MAINPNL_TE, &server_Te);
        GetCtrlVal(g_hmainPanel, MAINPNL_REFERINTA, &server_Refk);

        if (conectare_Client == 1)
        {
        transmisie_catre_client();
        }

        /* Regim manual: referinta intra direct in modelul procesului. */
        uk = server_Refk;
        Y_EE = iesire_EE_dipol(uk, uk_1);//iesire element de executie
        Y_IT = iesire_Proces(Y_EE, Y_EE_k_1);//iesire instalatie tehnologica
        Y_TR = iesire_Tr_element_aperiodic(Y_IT);//iesire traductor
        // Afisare Referinta
        PlotLine(g_hmainPanel, MAINPNL_GRAPH, tk_1, uk_1, tk, uk, VAL_BLUE);
        //Afisare raspuns proces
        PlotLine(g_hmainPanel, MAINPNL_GRAPH, tk_1, Y_TR_k_1, tk, Y_TR, VAL_RED);

        uk_2 = uk_1;
        uk_1 = uk;
        tk_1 = tk;
        tk = tk + server_Te;

        update_param();
        animatie_Bazin();
        } else {
				
	}
		
	break;
	}
	return 0;
}
