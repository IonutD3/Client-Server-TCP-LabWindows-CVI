/**************************************************************************/
/* Fisier de includere generat din resursa de interfata LabWindows/CVI (UIR)              */
/*                                                                        */
/* ATENTIE: Acest fisier este generat de LabWindows/CVI. Nu modificati direct continutul.*/
/**************************************************************************/

#include <userint.h>

#ifdef __cplusplus
    extern "C" {
#endif

     /* Panouri si controale ale interfetei. */

#define  MAINPNL                          1       /* callback: MainPanelCB */
#define  MAINPNL_TRANSMIT                 2       /* tip control: textBox, callback: (none) */
#define  MAINPNL_STRING                   3       /* tip control: string, callback: (none) */
#define  MAINPNL_RECEIVE                  4       /* tip control: textBox, callback: (none) */
#define  MAINPNL_CONNECTED                5       /* tip control: LED, callback: (none) */
#define  MAINPNL_AUTOMAT_MANUAL           6       /* tip control: binary, callback: comutarea_Automat_Manual */
#define  MAINPNL_ONLINE                   7       /* tip control: LED, callback: (none) */
#define  MAINPNL_CLEAR                    8       /* tip control: command, callback: ClearScreenCB */
#define  MAINPNL_GRAPH                    9       /* tip control: graph, callback: (none) */
#define  MAINPNL_CLIENT_NAME              10      /* tip control: string, callback: (none) */
#define  MAINPNL_CLIENT_IP                11      /* tip control: string, callback: (none) */
#define  MAINPNL_SERVER_NAME              12      /* tip control: string, callback: (none) */
#define  MAINPNL_SERVER_IP                13      /* tip control: string, callback: (none) */
#define  MAINPNL_DECORATION               14      /* tip control: deco, callback: (none) */
#define  MAINPNL_TEXTMSG                  15      /* tip control: textMsg, callback: (none) */
#define  MAINPNL_DECORATION_2             16      /* tip control: deco, callback: (none) */
#define  MAINPNL_REFERINTA                17      /* tip control: scale, callback: (none) */
#define  MAINPNL_TE                       18      /* tip control: numeric, callback: (none) */
#define  MAINPNL_START_APLICATIE          19      /* tip control: command, callback: Start_Aplicatie */
#define  MAINPNL_QUITBUTTON               20      /* tip control: command, callback: QuitCallback */
#define  MAINPNL_TIMER_SERVER             21      /* tip control: timer, callback: esantionare_Server */
#define  MAINPNL_NUMERICTANK              22      /* tip control: scale, callback: (none) */
#define  MAINPNL_R_INCHIS                 23      /* tip control: picture, callback: (none) */
#define  MAINPNL_R_DESCHIS_2_3            24      /* tip control: picture, callback: (none) */
#define  MAINPNL_R_DESCHIS_1_3            25      /* tip control: picture, callback: (none) */
#define  MAINPNL_R_DESCHIS_1_2            26      /* tip control: picture, callback: (none) */
#define  MAINPNL_R_DESCHIS                27      /* tip control: picture, callback: (none) */
#define  MAINPNL_SPLITTER_4               28      /* tip control: splitter, callback: (none) */
#define  MAINPNL_SPLITTER                 29      /* tip control: splitter, callback: (none) */
#define  MAINPNL_SPLITTER_2               30      /* tip control: splitter, callback: (none) */
#define  MAINPNL_LED                      31      /* tip control: LED, callback: (none) */


     /* Tablouri de controale. */

          /* Nu exista tablouri de controale in resursa UIR. */


     /* Bare de meniu, meniuri si elemente de meniu. */

          /* Nu exista bare de meniu in resursa UIR. */


     /* Prototipuri pentru callback-uri. */

int  CVICALLBACK ClearScreenCB(int panel, int control, int event, void *callbackData, int eventData1, int eventData2);
int  CVICALLBACK comutarea_Automat_Manual(int panel, int control, int event, void *callbackData, int eventData1, int eventData2);
int  CVICALLBACK esantionare_Server(int panel, int control, int event, void *callbackData, int eventData1, int eventData2);
int  CVICALLBACK MainPanelCB(int panel, int event, void *callbackData, int eventData1, int eventData2);
int  CVICALLBACK QuitCallback(int panel, int control, int event, void *callbackData, int eventData1, int eventData2);
int  CVICALLBACK Start_Aplicatie(int panel, int control, int event, void *callbackData, int eventData1, int eventData2);


#ifdef __cplusplus
    }
#endif