#include "Com_Util.h"

/**
 * @brief 延时函数实现
 * 
 * 基于11.0592MHz晶振实现精确毫秒级延时
 * 通过嵌套循环实现延时，内层循环消耗约1ms时间
 * 
 * @param count 延时毫秒数
 */
void Com_Util_Delay1ms(u16 count) //@11.0592MHz
{
    u8 i, j;  // 内层循环计数变量

    // 外层循环控制总延时时间
    while (count > 0)
    {
        count--;         // 减少延时计数
        _nop_();         // 插入空操作指令
        i = 2;           // 设置内层循环次数
        j = 199;         // 设置最内层循环次数
        do
        {
            // 最内层循环，消耗约1ms时间
            while (--j)
                ;
        } while (--i);   // 内层循环
    }
}
