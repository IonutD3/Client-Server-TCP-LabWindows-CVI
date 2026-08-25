/* Calculeaza coeficientii modelului discret al procesului la pornire. */
void update_param(void);

int CVICALLBACK Start_Aplicatie(int panel, int control, int event,
                                void *callbackData, int eventData1, int eventData2)
{   
	switch (event)
	{
		case EVENT_COMMIT:
        /* Citeste regimul de lucru, perioada de esantionare si referinta. */
        GetCtrlVal(g_hmainPanel, MAINPNL_TE, &server_Te);
        GetCtrlVal(g_hmainPanel, MAINPNL_AUTOMAT_MANUAL, &var_A_M);
        //Dezactiveaza Butonul START APLICATIE
	SetCtrlAttribute (g_hmainPanel,MAINPNL_START_APLICATIE, ATTR_DIMMED,1); 
	tk_1 = 0; 
        tk = server_Te;

	GetCtrlVal (g_hmainPanel, MAINPNL_AUTOMAT_MANUAL, &var_A_M);
	GetCtrlVal (g_hmainPanel, MAINPNL_TE, &server_Te); 
	GetCtrlVal (g_hmainPanel, MAINPNL_REFERINTA, &server_Refk);

        /* Constantele procesului sunt discretizate in functie de Te. */
        T1 = 8;
        T2 = 5;
        T3 = 24;
        //formarea dipolilor si aperiodicului
        C2_1 = server_Te / (server_Te + T3);
        C1_2 = T1 / (server_Te + T2);
        C1_1 = server_Te / (server_Te + T2);
        C_aperiodic_TR = server_Te / (server_Te + T_element_aperiodic_TR);
        C_1_dipol_EE = server_Te / (server_Te + T_2_dipol_EE);
        C_2_dipol_EE = T_1_dipol_EE / (server_Te + T_2_dipol_EE);

        /* Porneste timerul care executa modelul in regim manual. */
        SetCtrlAttribute(g_hmainPanel, MAINPNL_TIMER_SERVER, ATTR_INTERVAL, server_Te);
        SetCtrlAttribute(g_hmainPanel, MAINPNL_TIMER_SERVER, ATTR_ENABLED, 1);
        SetCtrlVal(g_hmainPanel, MAINPNL_LED, 1);
			
        break;
	}
	return 0;
}
