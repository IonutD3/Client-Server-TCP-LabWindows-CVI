/* Schimba regimul de lucru al Serverului intre automat si manual. */
void update_valori(void);

int CVICALLBACK comutarea_Automat_Manual(int panel, int control, int event,
                                         void *callbackData, int eventData1, int eventData2)
{
	switch (event)
	{
		case EVENT_COMMIT:
        GetCtrlVal(g_hmainPanel, MAINPNL_AUTOMAT_MANUAL, &var_A_M);

        if (var_A_M == 0)
        {
            /* In automat, timerul Serverului este oprit. */
            SetCtrlAttribute(g_hmainPanel, MAINPNL_REFERINTA, ATTR_DIMMED, 1);
            SetCtrlAttribute(g_hmainPanel, MAINPNL_TE, ATTR_DIMMED, 1);
            transmisie_catre_client();
            SetCtrlVal(g_hmainPanel, MAINPNL_LED, 0);
            SetCtrlAttribute(g_hmainPanel, MAINPNL_TIMER_SERVER, ATTR_ENABLED, 0);
        }
        else
        {
            /* In manual, Serverul ruleaza modelul la perioada Te. */
            SetCtrlAttribute(g_hmainPanel, MAINPNL_REFERINTA, ATTR_DIMMED, 0);
            SetCtrlAttribute(g_hmainPanel, MAINPNL_TE, ATTR_DIMMED, 0);
            SetCtrlVal(g_hmainPanel, MAINPNL_LED, 1);
            SetCtrlAttribute(g_hmainPanel, MAINPNL_TIMER_SERVER, ATTR_INTERVAL, server_Te);
            SetCtrlAttribute(g_hmainPanel, MAINPNL_TIMER_SERVER, ATTR_ENABLED, 1);
            transmisie_catre_client();
        }
        break;
	}
	return 0;
}

/* Sterge mesajele afisate in caseta de receptie a Clientului. */
int CVICALLBACK ClearScreenCB(int panel, int control, int event,
                              void *callbackData, int eventData1, int eventData2)
{
    if (event == EVENT_COMMIT)
        ResetTextBox(panel, MAINPNL_RECEIVE, "");

    return 0;
}

/* Afiseaza informatia despre erorile TCP. */
static void ReportTCPError(void)
{
    if (g_TCPError < 0)
    {
        char messageBuffer[1024];

        sprintf(messageBuffer, 
			"TCP library error message: %s\nSystem error message: %s", 
			GetTCPErrorString (g_TCPError), GetTCPSystemErrorString());
		MessagePopup ("Error", messageBuffer);
		}
}

/* Opreste interfata Serverului la apasarea butonului Stop. */
int CVICALLBACK QuitCallback(int panel, int control, int event,
                             void *callbackData, int eventData1, int eventData2)
{
	switch (event)
	{
		case EVENT_COMMIT:
			QuitUserInterface (0);
			break;
	}
	return 0;
}

/* Opreste interfata Serverului la inchiderea ferestrei principale. */
int CVICALLBACK MainPanelCB(int panel, int event, void *callbackData,
                            int eventData1, int eventData2)
{
    if (event == EVENT_CLOSE)
        QuitUserInterface(0);

    return 0;
}
