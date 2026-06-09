#ifndef _QX_A11_H
#define _QX_A11_H


#define MAIN_Fosc		11059200L	//定义主时钟
#define Main_Fosc_KHZ	(MAIN_Fosc / 1000)
#define BAUD 9600 //UART 波特率


sbit IN1 = P1^0; //为1 左电机正转
sbit IN2 = P1^1; //为1 左电机反转
sbit IN3 = P1^2; //为1 右电机反转
sbit IN4 = P1^3; //为1 右电机正转



sbit Tra_Left  = P3^5;   // 左侧传感器
sbit Tra_Right = P3^4;   // 右侧传感器



sbit beep = P2^2;//蜂鸣器



/*超声波接口*/
sbit EchoPin = P2^0; //超声波模块Echo	接收端
sbit TrigPin = P2^1; //超声波模块Trig	控制端



#define Timer1On			TR1 = 1			//启动定时器1
#define Timer1Off			TR1 = 0			//关闭定时器1
#define EA_on				  EA = 1			//开始总中断
#define EA_off				EA = 0			//关闭总中断

#endif