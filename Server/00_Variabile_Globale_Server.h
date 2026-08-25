/* Variabile globale si prototipuri folosite de aplicatia Server. */

int CVICALLBACK ServerTCP_INT_Comunicatie(unsigned handle, int event, int error,
                                          void *callbackData);
static void ReportTCPError(void);
int transmisie_catre_client(void);
int animatie_Bazin(void);

/* Starea conexiunii si identificatorul panoului principal. */
static unsigned int g_hconversation = 0;
static int g_hmainPanel = 0;
static int g_TCPError = 0;

/* Parametrii de functionare primiti sau introdusi in interfata. */
double server_Te;
double server_Refk;
//Variabila Automat / Manual Server
double var_A_M;
int conectare_Client = 0;

double tk_1 = 0, tk = 0;

/* Semnale de comanda, regulator si iesire. */
double y_Proces_k, y_Proces_k_1, y_Proces_k_2;
double uk, uk_1, uk_2;
double Y_PID, Y_PID_k_1 = 0, Y_PID_k_2 = 0;
double epsk_2, epsk_1, epsk;
double yPIDk_2, yPIDk_1, yPIDk;
double alpha, Kr, Ti, Td;
double p0, p1, p2, q0, q1, q2;
double a1, a2, b0, b1, b2;
double E, E_k_1 = 0, E_k_2 = 0;

/* Coeficientii modelului procesului discretizat. */
float C1_1, C1_2, C2_1, C_aperiodic_TR, C_1_dipol_EE, C_2_dipol_EE;
float T_element_aperiodic_TR = 0.5;
float T1, T2, T3;
float T_1_dipol_EE = 2.3;
float T_2_dipol_EE = 1.6;
double local_yk1, local_yk2, local_yk1_1, local_yk2_1;

double Y_EE, Y_EE_k_1 = 0, Y_EE_k_2 = 0;
double Y_IT, Y_IT_k_1 = 0, Y_IT_k_2 = 0;
double Y_TR, Y_TR_k_1 = 0;
