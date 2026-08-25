/*
 * Callback TCP al Clientului.
 * La receptionarea datelor, citeste pachetul si actualizeaza interfata.
 * La deconectarea Serverului, inchide aplicatia Client.
 */
int CVICALLBACK ClientTCP_INT_Comunicatie(unsigned handle, int event, int error,
                                          void *callbackData)
{
    char receiveBuf[256] = {0};
    ssize_t dataSize = sizeof(receiveBuf) - 1;

    switch (event)
    {
        case TCP_DATAREADY:
            receptie_de_la_server(receiveBuf, dataSize);
            break;

        case TCP_DISCONNECT:
            MessagePopup("Client TCP", "Serverul a inchis conexiunea!");
            SetCtrlVal(g_hmainPanel, MAINPNL_CONNECTED, 0);
            g_connected = 0;
            MainPanelCB(0, EVENT_CLOSE, 0, 0, 0);
            break;
    }

    return 0;
}
