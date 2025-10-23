#ifndef __INT_MATRIXKEY_H__
#define __INT_MATRIXKEY_H__
#include "Com_Util.h"

/**
 * @brief 检测矩阵按键是否被按下
 * 
 * 扫描4x4矩阵键盘，识别按下的按键并返回对应编码
 * 
 * @return u8 返回按键编码：
 *             0-9: 数字键0-9
 *             127: 清零键(C)
 *             250: 加法键(+)
 *             251: 减法键(-)
 *             252: 乘法键(*)
 *             253: 除法键(/)
 *             254: 等号键(=)
 *             128: 无按键按下
 */
u8 Int_MatrixKey_CheckSWPressed();

#endif /* __INT_MATRIXKEY_H__ */
