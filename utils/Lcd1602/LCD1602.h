#ifndef __LCD1602_H__
#define __LCD1602_H__
#include "type_def.h"

//用户调用函数：
void LCD_Init();
void LCD_ShowChar(uint8_t Line,uint8_t Column,char Char);
void LCD_ShowString(uint8_t Line,uint8_t Column,char *String);
void LCD_ShowNum(uint8_t Line,uint8_t Column,unsigned int Number,uint8_t Length);
void LCD_ShowSignedNum(uint8_t Line,uint8_t Column,int Number,uint8_t Length);
void LCD_ShowHexNum(uint8_t Line,uint8_t Column,unsigned int Number,uint8_t Length);
void LCD_ShowBinNum(uint8_t Line,uint8_t Column,unsigned int Number,uint8_t Length);

#endif
