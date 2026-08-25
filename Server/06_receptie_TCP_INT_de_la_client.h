/*
 * Callback TCP al Serverului.
 * Serverul accepta un singur Client simultan, primeste pachete si trimite
 * inapoi starea procesului si informatiile necesare interfetei Clientului.
 */
int CVICALLBACK ServerTCP_INT_Comunicatie(unsigned handle, int event, int error,
                                          void *callbackData)
{
    char receiveBuf[256] = {0};
    ssize_t dataSize = sizeof(receiveBuf) - 1;
    char addrBuf[31];

    switch (event)
    {
        case TCP_CONNECT:
            if (g_hconversation)
            {
                /* Este deja conectat un Client, deci conexiunea este refuzata. */
                tcpChk(GetTCPPeerAddr(handle, addrBuf, 31));
                sprintf(receiveBuf, "-- Conexiune refuzata de la %s --\n", addrBuf);
                SetCtrlVal(g_hmainPanel, MAINPNL_RECEIVE, receiveBuf);
                tcpChk(DisconnectTCPClient(handle));
            }
            else
            {
                /* Retine conexiunea si afiseaza datele Clientului. */
                g_hconversation = handle;
                conectare_Client = 1;
                SetCtrlVal(g_hmainPanel, MAINPNL_CONNECTED, 1);

                tcpChk(GetTCPPeerAddr(g_hconversation, addrBuf, 31));
                SetCtrlVal(g_hmainPanel, MAINPNL_CLIENT_IP, addrBuf);
                tcpChk(GetTCPPeerName(g_hconversation, receiveBuf, 256));
                SetCtrlVal(g_hmainPanel, MAINPNL_CLIENT_NAME, receiveBuf);

                sprintf(receiveBuf, "-- Conexiune noua de la %s --\n", addrBuf);
                SetCtrlVal(g_hmainPanel, MAINPNL_RECEIVE, receiveBuf);
                SetCtrlAttribute(g_hmainPanel, MAINPNL_STRING, ATTR_DIMMED, 0);
                SetCtrlAttribute(g_hmainPanel, MAINPNL_AUTOMAT_MANUAL, ATTR_DIMMED, 0);

                /* Biblioteca TCP inchide automat conexiunea la deconectare. */
                tcpChk(SetTCPDisconnectMode(g_hconversation, TCP_DISCONNECT_AUTO));
            }
            break;

        case TCP_DATAREADY:
            receptie_de_la_client(receiveBuf, dataSize);
            animatie_Bazin();
            break;

        case TCP_DISCONNECT:
            if (handle == g_hconversation)
            {
                conectare_Client = 0;
                SetCtrlVal(g_hmainPanel, MAINPNL_CONNECTED, 0);
                g_hconversation = 0;
                SetCtrlVal(g_hmainPanel, MAINPNL_CLIENT_IP, "");
                SetCtrlVal(g_hmainPanel, MAINPNL_CLIENT_NAME, "");
                SetCtrlVal(g_hmainPanel, MAINPNL_RECEIVE, "-- Client deconectat --\n");
                SetCtrlAttribute(g_hmainPanel, MAINPNL_STRING, ATTR_DIMMED, 1);
            }
            break;
    }

Done:
    return 0;
}
