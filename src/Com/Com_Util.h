#ifndef __COM_UTIL_H__
#define __COM_UTIL_H__
#include <INTRINS.H>

// 定义8位无符号整型别名，范围0-255
typedef unsigned char u8;
// 定义16位无符号整型别名，范围0-65535
typedef unsigned int u16;
// 定义32位有符号整型别名，范围-2147483648到2147483647
typedef signed long int uu32;
// 定义双精度浮点数别名
typedef double d32;


/**
 * @brief 延时一定时长
 * 
 * 基于11.0592MHz晶振的精确延时函数，用于按键消抖和数码管扫描
 *
 * @param count 延时时长，单位1ms，例如count=10表示延时10毫秒
 */
void Com_Util_Delay1ms(u16 count);

#endif
