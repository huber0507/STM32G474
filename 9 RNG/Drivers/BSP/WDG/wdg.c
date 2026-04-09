/**
 ****************************************************************************************************
 * @file        wdg.c
 * @author      正点原子团队(ALIENTEK)
 * @version     V1.0
 * @date        2023-08-01
 * @brief       看门狗 驱动代码
 * @license     Copyright (c) 2020-2032, 广州市星翼电子科技有限公司
 ****************************************************************************************************
 * @attention
 *
 * 实验平台：正点原子 STM32G474开发板
 * 在线视频：www.yuanzige.com
 * 技术论坛：http://www.openedv.com/forum.php
 * 公司网址：www.alientek.com
 * 购买地址：zhengdianyuanzi.tmall.com
 *
 * 修改说明
 * V1.0 20230801
 * 第一次发布
 *
 ****************************************************************************************************
 */

#include "./BSP/WDG/wdg.h"



IWDG_HandleTypeDef iwdg_handler; /* 独立看门狗句柄 */

/**
 * @brief       初始化独立看门狗 
 * @param       prer: IWDG_PRESCALER_4~IWDG_PRESCALER_256,对应4~256分频
 * @arg         分频因子 = 4 * 2^prer. 但最大值只能是256!
 * @param       rlr: 自动重装载值,0~0XFFF. 
 * @note        时间计算(大概):Tout=((4 * 2^prer) * rlr) / 32 (ms). 
 * @retval      无
 */
void iwdg_init(uint32_t prer, uint16_t rlr)
{
    iwdg_handler.Instance = IWDG;
    iwdg_handler.Init.Prescaler = prer;             /* 设置IWDG分频系数 */
    iwdg_handler.Init.Reload = rlr;                 /* 从加载寄存器 IWDG->RLR 重装载值 */
    iwdg_handler.Init.Window = IWDG_WINDOW_DISABLE; /* 本实验独立看门狗所以不使能窗口 */
    HAL_IWDG_Init(&iwdg_handler);                   /* 初始化IWDG并使能 */
}

/**
 * @brief       喂独立看门狗
 * @param       无
 * @retval      无
 */
void iwdg_feed(void)
{
    HAL_IWDG_Refresh(&iwdg_handler);    /* 喂狗 */
}



/**
 * @brief 新增检查复位源函数
 */
void check_reset_source(void)
{
    // 【任务11】检查复位源
    // 提示：
    // if(__HAL_RCC_GET_FLAG(RCC_FLAG_IWDGRST) == SET)
    // {
    //     1. printf打印看门狗复位
    //     2. 清除复位标志
    // }
    // else
    // {
    //     1. printf打印上电复位
    // }
    // 你的代码写在这里：

    // 1. 检查看门狗复位标志位
    if(__HAL_RCC_GET_FLAG(RCC_FLAG_IWDGRST) == SET)
    {
        // 2. 如果是看门狗复位，串口打印一句话
        // 提示：printf(">>> Watchdog Reset!\r\n");
        // 你的代码写在这里：
				printf(">>> Watchdog Reset!\r\n");

        // 3. 清除复位标志，避免下次开机误判
        // 提示：__HAL_RCC_CLEAR_RESET_FLAGS();
        // 你的代码写在这里：
				__HAL_RCC_CLEAR_RESET_FLAGS();

    }
    else
    {
        // 4. 如果不是看门狗复位，就是正常上电
        // 提示：printf(">>> Power On Reset!\r\n");
        // 你的代码写在这里：
			printf(">>> Power On Reset!\r\n");

    }
}
