#ifndef GSM_H
#define GSM_H

void GSM_Init(void);
void GSM_SendSMS(unsigned char *number,
                 unsigned char *message);
void GSM_SendAlert(void);

#endif
