#include "Int_DigitalTube.h"

/**
 * @brief 控制单个数码管显示
 * 
 * 通过位选和段选控制指定数码管显示特定字符
 * 先关闭所有显示，再设置位选和段选，最后打开显示
 * 
 * @param dig 位选值，确定要点亮第几个数码管(0-7)
 * @param dat 段选值，确定要显示的字符
 */
static void Int_DigitalTube_DisplaySingle(u8 dig, u8 dat)
{
    // 关掉当前数码管，防止重影
    P0 = 0;
    
    // 完成位选，确定要点亮哪个数码管
    // 先清除原来位选设置(P1.3-P1.5)
    P1 &= 0xC7;
    
    // 计算新的位选值并设置
    // 将dig左移3位对齐到P1.3-P1.5
    dig <<= 3;
    P1 |= dig;

    // 段选，确定数码管显示什么内容
    P0 = dat;
}

/**
 * @brief 数码管刷新主程序
 * 
 * 依次刷新8位数码管显示内容
 * 通过人眼视觉暂留效应实现多位数码管同时显示的效果
 */
void Int_DigitalTube_Refresh()
{
    u8 i;  // 数码管位数循环计数器
    
    // 依次刷新8位数码管，每次只点亮一个
    for (i = 0; i < 8; i++) {
        Int_DigitalTube_DisplaySingle(i, s_digital_buffer[i]);
        
        // 延时增加占空比，控制亮度
        Com_Util_Delay1ms(1);
    }
}

/**
 * @brief 数码管初始化
 * 
 * 初始化数码管和LED相关IO口状态
 * 关闭LED显示，使能数码管显示
 */
void Int_DigitalTube_Init()
{
    // 关闭LED显示
    LED_EN = 0;

    // 打开数码管显示
    SMG_EN = 0;
}

/**
 * @brief 显示数字
 * 
 * 将传入的数字转换为数码管显示格式
 * 处理超出显示范围的情况、负数、小数等情况
 * 
 * @param num 要显示的数字
 */
void Int_DigitalTube_DisplayNum(d32 num)
{
    u8 i;      // 循环计数器
    u8 tmp = 0; // 符号标志，0表示正数，0x40表示负数
    
    // 检查数字是否超出显示范围
    // 正数最大显示99999999，负数最大显示-9999999
    if (num > 99999999.0 || num < -9999999.0) {
        // 超出范围显示错误符号"E"(0x76)
        for (i = 0; i < 8; i++) {
            s_digital_buffer[i] = 0x76;
        }
        return;
    }
    
    // 将显存清零，准备新数据显示
    for (i = 0; i < 8; i++) {
        s_digital_buffer[i] = 0;
    }
    
    // 处理负数情况
    if (num < 0) {
        num = -1 * num;  // 转为正数处理
        tmp = 0x40;      // 设置负号标志
    }
    
    // 处理零的特殊情况
    if (num == 0) {
        s_digital_buffer[7] = s_digital_codes[0];  // 最低位显示0
        return;
    }
    
    // 判断是整数还是小数并分别处理
    if (num == (uu32)num) {
        // 整数处理
        num = (uu32)num;
        Int_DigitalTube_Display_zheng_Num(num, tmp);
    } else {
        // 小数处理
        Int_DigitalTube_Display_X_Num(num, tmp);
    }
}

/**
 * @brief 处理小数显示
 * 
 * 将包含小数部分的数字转换为数码管显示格式
 * 四舍五入保留最多两位小数
 * 
 * @param num 要显示的小数
 * @param tmp 符号位
 */
void Int_DigitalTube_Display_X_Num(d32 num, u8 tmp)
{
    u8 i;              // 循环计数器
    d32 x_num = 0.0;   // 小数部分
    uu32 z_num = 0;    // 整数部分
    u8 count = 0;      // 小数位计数
    u8 n = 0;          // 位移计数
    u8 codes_index = 0;// 数码管编码索引
    d32 tmp_num;       // 临时计算变量
    
    // 分离整数部分和小数部分
    z_num = (uu32)num;         // 获取整数部分
    x_num = num - (d32)z_num;  // 获取小数部分
    tmp_num = x_num;           // 保存原始小数部分

    // 处理小数部分，最多两位
    while (x_num > 0.0) {
        x_num = tmp_num;              // 恢复小数部分
        x_num = x_num * 10.0;         // 小数点右移一位
        tmp_num = x_num - (d32)((u8)x_num);  // 获取新的小数部分
        
        // 四舍五入处理（第三位小数）
        if (count > 1) {
            if ((x_num - tmp_num) >= 5) {
                // 第三位小数>=5，第二位进1
                s_digital_buffer[7] = s_digital_codes[codes_index + 1];
            }
            break;
        }
        
        // 获取当前小数位的整数值
        codes_index = (u8)(x_num - tmp_num);

        // 移动已处理的数码管显示内容，为新数字腾出位置
        while (n != 0) {
            s_digital_buffer[8 - n - 1] = s_digital_buffer[8 - n];
            n--;
        }

        // 在最右边显示当前小数位
        s_digital_buffer[7] = s_digital_codes[codes_index];
        count = count + 1;  // 小数位计数增加
        n = count;          // 更新位移计数
    }
    
    // 处理整数部分和小数点显示
    // 在整数部分最低位添加小数点
    s_digital_buffer[7 - count] = s_digital_codes[z_num % 10] | 0x80;
    z_num = z_num / 10;  // 去掉已处理的最低位
    i = 7 - count - 1;   // 计算下一个显示位置
    
    // 依次显示整数部分各位数字
    while (z_num != 0) {
        s_digital_buffer[i] = s_digital_codes[z_num % 10];
        i--;
        z_num /= 10;
    }
    
    // 显示符号位（如果有）
    s_digital_buffer[i] = tmp;
}

/**
 * @brief 处理整数显示
 * 
 * 将整数转换为数码管显示格式
 * 从右向左依次显示各位数字
 * 
 * @param num 要显示的整数
 * @param tmp 符号位
 */
void Int_DigitalTube_Display_zheng_Num(uu32 num, u8 tmp)
{
    u8 i;  // 数码管位置索引
    
    // 从最右侧数码管开始显示数字
    i = 7;
    while (num > 0) {
        // 对显存赋值，显示当前最低位数字
        s_digital_buffer[i] = s_digital_codes[num % 10];
        i--;        // 移动到左边一个数码管
        num /= 10;  // 去掉已显示的最低位
    }
    
    // 显示符号位（如果是负数）
    s_digital_buffer[i] = tmp;
}
