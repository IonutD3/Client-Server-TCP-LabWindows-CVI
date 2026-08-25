/* Actualizeaza animatia bazinului in functie de referinta. */
int animatie_Bazin()
{
			SetCtrlVal (g_hmainPanel, MAINPNL_NUMERICTANK, client_Refk);
			if(client_Refk<20)	
			{
				SetCtrlAttribute (g_hmainPanel, MAINPNL_R_DESCHIS, ATTR_VISIBLE , 0);
				SetCtrlAttribute (g_hmainPanel, MAINPNL_R_DESCHIS_1_3, ATTR_VISIBLE , 0); 
				SetCtrlAttribute (g_hmainPanel, MAINPNL_R_DESCHIS_1_2, ATTR_VISIBLE , 0); 
				SetCtrlAttribute (g_hmainPanel, MAINPNL_R_DESCHIS_2_3, ATTR_VISIBLE , 0); 
				SetCtrlAttribute (g_hmainPanel, MAINPNL_R_INCHIS, ATTR_VISIBLE , 1);
			}
			if((client_Refk>=20)&&(client_Refk<40))	
			{
				SetCtrlAttribute (g_hmainPanel, MAINPNL_R_DESCHIS, ATTR_VISIBLE , 0);
				SetCtrlAttribute (g_hmainPanel, MAINPNL_R_DESCHIS_1_3, ATTR_VISIBLE , 1); 
				SetCtrlAttribute (g_hmainPanel, MAINPNL_R_DESCHIS_1_2, ATTR_VISIBLE , 0); 
				SetCtrlAttribute (g_hmainPanel, MAINPNL_R_DESCHIS_2_3, ATTR_VISIBLE , 0); 
				SetCtrlAttribute (g_hmainPanel, MAINPNL_R_INCHIS, ATTR_VISIBLE , 0);
			}
			if((client_Refk>=40)&&(client_Refk<60))	
			{
				SetCtrlAttribute (g_hmainPanel, MAINPNL_R_DESCHIS, ATTR_VISIBLE , 0);
				SetCtrlAttribute (g_hmainPanel, MAINPNL_R_DESCHIS_1_3, ATTR_VISIBLE , 0); 
				SetCtrlAttribute (g_hmainPanel, MAINPNL_R_DESCHIS_1_2, ATTR_VISIBLE , 1); 
				SetCtrlAttribute (g_hmainPanel, MAINPNL_R_DESCHIS_2_3, ATTR_VISIBLE , 0); 
				SetCtrlAttribute (g_hmainPanel, MAINPNL_R_INCHIS, ATTR_VISIBLE , 0);
			}
			if((client_Refk>=60)&&(client_Refk<80))	
			{
				SetCtrlAttribute (g_hmainPanel, MAINPNL_R_DESCHIS, ATTR_VISIBLE , 0);
				SetCtrlAttribute (g_hmainPanel, MAINPNL_R_DESCHIS_1_3, ATTR_VISIBLE , 0); 
				SetCtrlAttribute (g_hmainPanel, MAINPNL_R_DESCHIS_1_2, ATTR_VISIBLE , 0); 
				SetCtrlAttribute (g_hmainPanel, MAINPNL_R_DESCHIS_2_3, ATTR_VISIBLE , 1); 
				SetCtrlAttribute (g_hmainPanel, MAINPNL_R_INCHIS, ATTR_VISIBLE , 0);
			}
			if(client_Refk>=80)	
			{
				SetCtrlAttribute (g_hmainPanel, MAINPNL_R_DESCHIS, ATTR_VISIBLE , 1);
				SetCtrlAttribute (g_hmainPanel, MAINPNL_R_DESCHIS_1_3, ATTR_VISIBLE , 0); 
				SetCtrlAttribute (g_hmainPanel, MAINPNL_R_DESCHIS_1_2, ATTR_VISIBLE , 0); 
				SetCtrlAttribute (g_hmainPanel, MAINPNL_R_DESCHIS_2_3, ATTR_VISIBLE , 0); 
				SetCtrlAttribute (g_hmainPanel, MAINPNL_R_INCHIS, ATTR_VISIBLE , 0);
			}
return 0;
}
