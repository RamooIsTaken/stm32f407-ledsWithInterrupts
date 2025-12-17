/*
 * butonDriver.h
 *
 *  Created on: Dec 17, 2025
 *      Author: remzi
 */

#ifndef SRC_BUTONDRIVER_H_
#define SRC_BUTONDRIVER_H_

void butonIntInit(void);
void butonInit(void);
int getButonState(void);
void EXTI0_IRQHandler(void);


#endif /* SRC_BUTONDRIVER_H_ */
