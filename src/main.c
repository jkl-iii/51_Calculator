/**
 * @file main.c
 * @brief 计算器主程序文件
 * 
 * 实现一个基于AT89C52单片机的简单计算器
 * 支持基本四则运算（加、减、乘、除）
 * 通过矩阵键盘输入，数码管显示结果
 */

#include "int/Int_DigitalTube.h"
#include "Int_MatrixKey.h"
#include "Int_Calculation.h"

/**
 * @brief 主函数
 * 
 * 系统初始化后进入主循环
 * 不断扫描键盘输入并更新数码管显示
 */
void main()
{
    u8 key_code = 0;   // 按键编码
    d32 key_num = 0;   // 当前输入的数字
    u8 op = 0;         // 操作符标识
    u8 flag1 = 0;      // 按键处理标志
    
    // 初始化数码管显示
    Int_DigitalTube_Init();

    // 主循环，持续处理按键输入和显示更新
    while (1) {
        // 扫描矩阵键盘获取按键编码
        key_code = Int_MatrixKey_CheckSWPressed();
        
        // 如果有按键按下（非空闲状态）
        if (key_code != 128) {
            flag1 = 0;  // 重置按键处理标志
            
            // 处理加法操作符按键 (+)
            if (key_code == 250) {
                op = 1;              // 设置加法操作符标识
                Int_Calculation_InputOperator(key_num, op);  // 执行计算
                key_num = 0;         // 清空当前输入数字
                flag1 = 1;           // 标记已处理该按键
            }
            
            // 处理减法操作符按键 (-)
            if (key_code == 251) {
                op = 2;              // 设置减法操作符标识
                Int_Calculation_InputOperator(key_num, op);  // 执行计算
                key_num = 0;         // 清空当前输入数字
                flag1 = 1;           // 标记已处理该按键
            }
            
            // 处理乘法操作符按键 (*)
            if (key_code == 252) {
                op = 3;              // 设置乘法操作符标识
                Int_Calculation_InputOperator(key_num, op);  // 执行计算
                key_num = 0;         // 清空当前输入数字
                flag1 = 1;           // 标记已处理该按键
            }
            
            // 处理除法操作符按键 (/)
            if (key_code == 253) {
                op = 4;              // 设置除法操作符标识
                Int_Calculation_InputOperator(key_num, op);  // 执行计算
                key_num = 0;         // 清空当前输入数字
                flag1 = 1;           // 标记已处理该按键
            }

            // 处理等号按键 (=)，执行最终计算
            if (key_code == 254) {
                Int_Calculation_InputOperator(key_num, 0);  // 执行计算，0表示等号
                key_num = Int_Calculation_GetResult();      // 获取计算结果作为新的输入
                flag1 = 1;           // 标记已处理该按键
            }
            
            // 处理清零按键 (C)，重置所有状态
            if (key_code == 127) {
                Int_Calculation_Reset();                      // 重置计算器状态
                key_num = 0;                                  // 清空当前输入数字
                Int_DigitalTube_DisplayNum(key_num);          // 显示0
                flag1 = 1;                                    // 标记已处理该按键
            }
            
            // 处理数字按键（0-9），累加到当前输入数字
            if (flag1 == 0)
                key_num = Int_Calculation_num(key_num * 10 + key_code);
        }
        
        // 刷新数码管显示
        Int_DigitalTube_Refresh();
    }
}
