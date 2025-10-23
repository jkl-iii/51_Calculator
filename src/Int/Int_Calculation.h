#ifndef __INT_CALCULATION_H__
#define __INT_CALCULATION_H__
#include "Com_Util.h"
#include "STC89C5xRC.H"

/**
 * @brief 处理输入的数字
 * 
 * 将按键输入的数字进行处理并在数码管上显示
 * 
 * @param num 当前已输入的数字值
 * @return 处理后的数字值
 */
d32 Int_Calculation_num(d32 num);

/**
 * @brief 输入操作符并执行计算
 * 
 * 根据操作符标识执行相应的运算操作
 * 支持连续运算，按照运算优先级处理表达式
 * 
 * @param num 当前输入的数字
 * @param op 操作符标识：1:+, 2:-, 3:*, 4:/, 0:无操作符(等号)
 */
void Int_Calculation_InputOperator(d32 num, u8 op);

/**
 * @brief 获取当前计算结果
 * 
 * 计算并返回当前表达式的值
 * 
 * @return 当前计算结果
 */
d32 Int_Calculation_GetResult();

/**
 * @brief 重置计算器状态
 * 
 * 清空所有计算状态，为新的计算表达式做准备
 */
void Int_Calculation_Reset();

#endif /* __INT_CALCULATION_H__ */
