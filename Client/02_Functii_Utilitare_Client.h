/* Sterge mesajele afisate in caseta de receptie a Clientului. */
int CVICALLBACK ClearScreenCB(int panel, int control, int event,
                               void *callbackData, int eventData1, int eventData2)
{
    if (event == EVENT_COMMIT)
        ResetTextBox(panel, MAINPNL_RECEIVE, "");

    return 0;
}

/* Inchide interfata Clientului la inchiderea ferestrei principale. */
int CVICALLBACK MainPanelCB(int panel, int event, void *callbackData,
                            int eventData1, int eventData2)
{
    if (event == EVENT_CLOSE)
        QuitUserInterface(0);

    return 0;
}

/* Opreste aplicatia atunci cand este apasat butonul Stop. */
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

/* Afiseaza informatiile furnizate de biblioteca TCP in cazul unei erori. */
static void ReportTCPError(void)
{
	if (g_TCPError < 0)
		{
		char	messageBuffer[1024];
		sprintf(messageBuffer, 
			"TCP library error message: %s\nSystem error message: %s", 
			GetTCPErrorString (g_TCPError), GetTCPSystemErrorString());
		MessagePopup ("Error", messageBuffer);
		g_TCPError = 0;
    }
}
