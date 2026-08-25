/*
 * Variabile globale si prototipuri folosite de aplicatia Client.
 */

int CVICALLBACK ClientTCP_INT_Comunicatie(unsigned handle, int event, int error,
                                          void *callbackData);
static void ReportTCPError(void);

/* Starea conexiunii TCP si identificatorul panoului principal. */
static unsigned int g_hconversation = 0;
static int g_hmainPanel = 0;
static int g_connected = 0;
static int g_TCPError = 0;

/* Regimul de lucru: 0 = automat, 1 = manual. */
double var_A_M;

/* Referinta si perioada de esantionare primite de la Server. */
double client_Refk;
double client_Te;

/* Variabile pentru semnalul de comanda si raspunsul procesului. */
double y_Proces_k, y_Proces_k_1, y_Proces_k_2;
double uk, uk_1, uk_2;
float Y_PID, Y_PID_k_1 = 0, Y_PID_k_2 = 0;

/* Parametrii regulatorului PID discret. */
double epsk_2, epsk_1, epsk;
double yPIDk_2, yPIDk_1, yPIDk;
double alpha, Kr, Ti, Td;
double p0, p1, p2, q0, q1, q2;
double a1, a2, b0, b1, b2;

double E, E_k_1 = 0, E_k_2 = 0;

/* Momentele de esantionare folosite la reprezentarea grafica. */
double tk_1 = 0, tk = 0;

/* Coeficientii modelului procesului folosit local pentru afisare. */
float C1_1, C1_2, C2_1, C_aperiodic_TR, C_1_dipol_EE, C_2_dipol_EE;
float T_element_aperiodic_TR = 2.7f;
float T1, T2, T3;
float T_1_dipol_EE = 2.7f;
float T_2_dipol_EE = 5.4f;
double local_yk1, local_yk2, local_yk1_1, local_yk2_1;

double Y_EE, Y_EE_k_1 = 0, Y_EE_k_2 = 0;
double Y_IT, Y_IT_k_1 = 0, Y_IT_k_2 = 0;
double Y_TR, Y_TR_k_1 = 0;

double local_yPIDk, local_yPIDk_1 = 0, local_yPIDk_2 = 0;
