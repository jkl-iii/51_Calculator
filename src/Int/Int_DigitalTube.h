#ifndef __INT_DIGITALTUBE_H__
#define __INT_DIGITALTUBE_H__

#include <STC89C5xRC.H>
#include "../Com/Com_Util.h"

// 数码管使能引脚定义（P3.6）
#define SMG_EN P36

// LED使能引脚定义（P3.4）
#define LED_EN P34

// 数码管段选码表，定义0-9数字及特殊符号的显示编码
// 每个数值的每一位代表一个段，1表示点亮，0表示熄灭
static char s_digital_codes[12] = {
    0x3F, // 0 - 显示所有段除了中间一段
    0x06, // 1 - 只显示右上和右下两段
    0x5B, // 2 - 显示上、中、下横段和左下、右上竖段
    0x4F, // 3 - 显示上、中、下横段和右上、右下竖段
    0x66, // 4 - 显示中横段和右上、左上、右下竖段
    0x6D, // 5 - 显示上、中、下横段和左上、右下竖段
    0x7D, // 6 - 显示除了右上段外的所有段
    0x07, // 7 - 显示上横段和右上、右下竖段
    0x7F, // 8 - 显示所有段
    0x6F, // 9 - 显示除了左下段外的所有段
    0x40, // -   负号，只显示中间横段
    0x80  // .   小数点
};

// 数码管显示缓存数组，用于存储8位数码管各自要显示的内容
// 每个元素对应一个数码管的段选码
static u8 s_digital_buffer[8]; 




/**
 * @brief 数码管初始化方法
 * 
 * 初始化数码管显示相关IO口状态
 * 关闭LED显示，使能数码管显示
 */
void Int_DigitalTube_Init();

/**
 * @brief 让数码管的某一位显示特定的组合
 * 
 * 控制指定位置的数码管显示特定字符
 * 通过位选和段选控制实现
 * 
 * @param dig 位选，取值范围[0-7]，选择第几个数码管
 * @param dat 段选信号，决定数码管显示什么字符
 */
static void Int_DigitalTube_DisplaySingle(u8 dig, u8 dat);

/**
 * @brief 数码管刷新主程序，需要在循环中一直调用
 * 
 * 循环刷新所有8位数码管显示内容
 * 通过快速轮流点亮每位数码管实现整体显示效果
 */
void Int_DigitalTube_Refresh();

/**
 * @brief 设置数码管要显示的数字
 * 
 * 将数字转换为对应的段选码并存入显示缓存
 * 支持正负数和小数的显示
 * 
 * @param num 要显示的数字(注意小数只能显示两位（四舍五入）)
 */
void Int_DigitalTube_DisplayNum(d32 num);

/**
 * @brief 处理小数显示
 * 
 * 将小数部分转换为数码管显示格式
 * 最多保留两位小数并四舍五入
 * 
 * @param num 要显示的小数
 * @param tmp 符号位，0x40表示负数，0表示正数
 */
void Int_DigitalTube_Display_zheng_Num(uu32 num,u8 tmp);

/**
 * @brief 处理整数显示
 * 
 * 将整数部分转换为数码管显示格式
 * 
 * @param num 要显示的整数
 * @param tmp 符号位，0x40表示负数，0表示正数
 */
void Int_DigitalTube_Display_X_Num(d32 num,u8 tmp);

#endif /* __INT_DIGITALTUBE_H__ */
