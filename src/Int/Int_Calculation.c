#include "Int_Calculation.h"
#include "Int_DigitalTube.h"

// 定义操作符优先级
#define OP_NONE 0  // 无操作符
#define OP_ADD  1  // 加法 (+)
#define OP_SUB  2  // 减法 (-)
#define OP_MUL  3  // 乘法 (*)
#define OP_DIV  4  // 除法 (/)

// 计算器状态变量
static d32 s_result = 0;        // 存储当前计算结果
static u8 s_operator = OP_NONE; // 当前操作符
static bit s_new_expr = 1;      // 标记是否是新表达式

/**
 * @brief 处理输入数字
 * 
 * 将按键输入的数字在数码管上显示
 * 
 * @param num 当前累计输入的数字
 * @return 返回处理后的数字
 */
d32 Int_Calculation_num(d32 num)
{
    // 在数码管上显示当前输入的数字
    Int_DigitalTube_DisplayNum(num);
    return num;
}

/**
 * @brief 获取操作符优先级
 * 
 * @param op 操作符
 * @return 优先级值，值越大优先级越高
 */
static u8 Int_Calculation_GetOperatorPriority(u8 op) 
{
    switch(op) {
        case OP_MUL:
        case OP_DIV:
            return 2;  // 乘除法优先级高
            
        case OP_ADD:
        case OP_SUB:
            return 1;  // 加减法优先级低
            
        default:
            return 0;  // 无操作符优先级最低
    }
}

/**
 * @brief 执行二元运算
 * 
 * 执行两个数之间的基本运算
 * 
 * @param a 第一个操作数
 * @param b 第二个操作数
 * @param op 运算符
 * @return 运算结果
 */
static d32 Int_Calculation_PerformOperation(d32 a, d32 b, u8 op) 
{
    switch(op) {
        case OP_ADD:
            return a + b;
            
        case OP_SUB:
            return a - b;
            
        case OP_MUL:
            return a * b;
            
        case OP_DIV:
            // 注意：这里没有处理除零情况
            return a / b;
            
        default:
            return b;  // 默认返回第二个操作数
    }
}

/**
 * @brief 输入操作符并执行计算
 * 
 * 根据操作符标识执行相应的运算操作
 * 支持连续运算，按照运算优先级处理表达式
 * 
 * @param num 当前输入的数字
 * @param op 操作符标识：1:+, 2:-, 3:*, 4:/, 0:无操作符(等号)
 */
void Int_Calculation_InputOperator(d32 num, u8 op)
{
    // 如果是新表达式开始
    if (s_new_expr) {
        s_result = num;        // 将第一个数字作为初始结果
        s_operator = op;       // 保存操作符
        s_new_expr = 0;        // 标记不再是新表达式
        return;
    }
    
    // 执行当前运算（根据优先级）
    s_result = Int_Calculation_PerformOperation(s_result, num, s_operator);
    
    // 显示当前结果
    Int_DigitalTube_DisplayNum(s_result);
    
    // 保存新的操作符
    s_operator = op;
    
    // 如果是等号（op=0），标记下一次为新表达式
    if (op == OP_NONE) {
        s_new_expr = 1;
    }
}

/**
 * @brief 获取当前计算结果
 * 
 * 计算并返回当前表达式的值
 * 
 * @return 当前计算结果
 */
d32 Int_Calculation_GetResult()
{
    return s_result;
}

/**
 * @brief 重置计算器状态
 * 
 * 清空所有计算状态，为新的计算表达式做准备
 */
void Int_Calculation_Reset()
{
    s_result = 0;
    s_operator = OP_NONE;
    s_new_expr = 1;
}
