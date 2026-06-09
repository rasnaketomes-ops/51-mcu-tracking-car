#include <reg52.h>//51头文件
#include <QX_A11.h>//QX_A11智能小车配置文件
#include <intrins.h>
#include <stdio.h>




bit Timer1Overflow;	//计数器1溢出标志位


unsigned char disbuff[4]={0,0,0,0};


unsigned int LeftDistance = 0, RightDistance = 0, FrontDistance = 0; 


unsigned int DistBuf[5] = {0};

unsigned int Dis;//距离暂存变量





void Timer0_Init(void); //定时器0初始化
void Timer1_Init(void);//定时器1初始化

void Delay_Ms(unsigned int ms);//毫秒级延时函数



unsigned int QXMBOT_GetDistance(void);//获取超声波距离

void QXMBOT_TrigUltrasonic(void);// 触发超声波


int  flagtemp=0;


#define LCD_DATA P0       // P0 完整8位数据口


sbit RS = P2^6;
sbit RW = P2^5;
sbit EN = P2^7;

/*====================================
函数：void Delay_Ms(INT16U ms)
参数：ms，毫秒延时形参
描述：12T 51单片机自适应主时钟毫秒级延时函数
====================================*/
void Delay_Ms(unsigned int ms)
{
     unsigned int i;
	 do{
	      i = MAIN_Fosc / 96000; 
		  while(--i);   //96T per loop
     }while(--ms);
}


/*================== LCD1602 驱动 (8线并行) ==================*/
void LCD_WriteCmd(unsigned char cmd)
{
    RS = 0; RW = 0;
    LCD_DATA = cmd;
    EN = 1; Delay_Ms(1); EN = 0;
    Delay_Ms(2);
}

void LCD_WriteData(unsigned char dat)
{
    RS = 1; RW = 0;
    LCD_DATA = dat;
    EN = 1; Delay_Ms(1); EN = 0;
    Delay_Ms(2);
}

void LCD_Init(void)
{
    Delay_Ms(15);
    LCD_WriteCmd(0x38);  // 8线模式, 2行, 5x7点阵
    LCD_WriteCmd(0x0C);  // 显示开, 光标关, 闪烁关
    LCD_WriteCmd(0x06);  // 写入后地址自动加1, 光标右移
    LCD_WriteCmd(0x01);  // 清屏
    Delay_Ms(5);
}


void LCD_SetCursor(unsigned char row, unsigned char col)
{
    unsigned char addr;
    if(row == 0) addr = 0x80 + col;
    else addr = 0xC0 + col;
    LCD_WriteCmd(addr);
}

void LCD_ShowString(unsigned char row, unsigned char col, unsigned char *str)
{
    LCD_SetCursor(row, col);
    while(*str)
        LCD_WriteData(*str++);
}

void LCD_ShowDistance(unsigned int dist)
{
    char buf[16];
    if(dist >= 400)
        sprintf(buf, "Dist:--- cm   ");
    else
        sprintf(buf, "Dist:%03d cm   ", dist);
    LCD_ShowString(0, 0, (unsigned char*)buf);
}

//void LCD_ShowStatus(bit isMoving, bit isAvoiding)
//{
//    char buf[16];
//    if(isAvoiding)
//        sprintf(buf, "Status:AVOID   ");
//    else if(isMoving)
//        sprintf(buf, "Status:RUN     ");
//    else
//        sprintf(buf, "Status:STOP    ");
//    LCD_ShowString(1, 0, (unsigned char*)buf);
//}
 







/*********************************************
QX_A11智能小车PWM输出
入口参数：无
出口参数: 无
说明：装载PWM输出,如果设置全局变量pwm_left,pwm_right分别配置左右输出高电平时间
**********************************************/
/*================== 电机控制 (无PWM) ==================*/
void Motor_Stop(void)
{
    IN1 = 0; IN2 = 0;
    IN3 = 0; IN4 = 0;
	  //LCD_ShowString(1, 0, "stop");
}

void Motor_Forward(void)
{
    IN1 = 1; IN2 = 0;   // 左轮前进
    IN3 = 1; IN4 = 0;   // 右轮前进
	 // LCD_ShowString(1, 0, "run ");
}

void Motor_Back(void)
{
    IN1 = 0; IN2 = 1;   // 左轮后退
    IN3 = 0; IN4 = 1;   // 右轮后退
	  //LCD_ShowString(1, 0, "run ");
}

void Motor_TurnLeft(void)   // 原地左转
{
    IN1 = 0; IN2 = 1;   // 左轮后退
    IN3 = 1; IN4 = 0;   // 右轮前进
	  //LCD_ShowString(1, 0, "run ");
}

void Motor_TurnRight(void)  // 原地右转
{
    IN1 = 1; IN2 = 0;   // 左轮前进
    IN3 = 0; IN4 = 1;   // 右轮后退
	  //LCD_ShowString(1, 0, "run ");
}

void Motor_SpinLeft(void)   // 左轮转(用于轻微修正)
{
    IN1 = 0; IN2 = 0;   // 左轮停止
    IN3 = 1; IN4 = 0;   // 右轮前进
	 // LCD_ShowString(1, 0, "run ");
}

void Motor_SpinRight(void)  // 右轮转(用于轻微修正)
{
    IN1 = 1; IN2 = 0;   // 左轮前进
    IN3 = 0; IN4 = 0;   // 右轮停止
	 // LCD_ShowString(1, 0, "run ");
}


void  bizhang()
{

      Motor_Stop();	//停车
	    Delay_Ms(500);
	  
      Motor_TurnLeft(); //左转
	    Delay_Ms(245);
	
      Motor_Stop();	   //停车
	    Delay_Ms(500);
	  
      Motor_Forward();  //前进
	    Delay_Ms(640);
	
	    Motor_Stop();	  //停车
	    Delay_Ms(500);
	
	
      Motor_TurnRight();  //右转
	    Delay_Ms(260);

	    Motor_Stop();	  //停车
	    Delay_Ms(500);
	
      Motor_Forward();//前进   重点
	    Delay_Ms(780);	
			
		  Motor_Stop();	//停车
	    Delay_Ms(500);		
	
      Motor_TurnRight();//右转
	    Delay_Ms(240);	
			
			Motor_Stop();	//停车
	    Delay_Ms(500);
			

      Motor_Forward();//前进
	    Delay_Ms(550);	
			
			Motor_Stop();	//停车
	    Delay_Ms(500);
	
      Motor_TurnLeft(); //左转
	    Delay_Ms(175);	  

}


/*超声波触发*/
void QXMBOT_TrigUltrasonic()
{
	TrigPin = 0; //超声波模块Trig	控制端
	_nop_();
	_nop_();
	_nop_();
	_nop_();
	_nop_();
	TrigPin = 1; //超声波模块Trig	控制端
	_nop_();_nop_();_nop_();_nop_();_nop_();
	_nop_();_nop_();_nop_();_nop_();_nop_();
	_nop_();_nop_();_nop_();_nop_();_nop_();
	TrigPin = 0; //超声波模块Trig	控制端
}
/*====================================
函数名	：QXMBOT_GetDistance
参数	：无
返回值	：获取距离单位毫米
描述	：超声波测距
通过发射信号到收到回响信号的时间测试距离
单片机晶振11.0592Mhz
注意测距周期为60ms以上
====================================*/
unsigned int QXMBOT_GetDistance()
{
	unsigned int Distance = 0;	//超声波距离
	unsigned int  Time=0;		//用于存放定时器时间值
	QXMBOT_TrigUltrasonic();	//超声波触发
	while(!EchoPin);  	//判断回响信号是否为低电平
	Timer1On;			//启动定时器1
	while(EchoPin);		//等待收到回响信号
	Timer1Off;			//关闭定时器1
	Time=TH1*256+TL1;	//读取时间
	TH1=0;
	TL1=0;				//清空定时器
    Distance = (float)(Time*1.085)*0.17;//算出来是MM
	return(Distance);//返回距离				
}



/*================== 两路循迹控制 ==================*/
void TrackingControl(void)
{
    unsigned char left, right;
    
    left = Tra_Left;   // 读取传感器
    right = Tra_Right;
    
    // 正常循迹逻辑 (双传感器)
    if(left == 0 && right == 0)     // 都在黑线上 -> 直行
    {
        Motor_Forward();
    }
    else if(left == 0 && right == 1) // 偏右 -> 左转修正
    {
        Motor_SpinLeft();   // 右轮转, 左轮停
    }
    else if(left == 1 && right == 0) // 偏左 -> 右转修正
    {
        Motor_SpinRight();  // 左轮转, 右轮停
    }
    else if(left == 1 && right == 1) // 都出线(丢失)
    {
         Motor_Stop();       // 正常循迹丢失则停止(或原地转)
        
    }
}



/********************* Timer0初始化************************/
void Timer0_Init(void)
{
	TMOD |= 0x02;//定时器0，8位自动重装模块
	TH0 = 164;
	TL0 = 164;//11.0592M晶振，12T溢出时间约等于100微秒
	TR0 = 1;//启动定时器0
	ET0 = 1;//允许定时器0中断	
}
/*定时器1初始化*/
void Timer1_Init(void)		
{
	TMOD |= 0x10;	//定时器1工作模式1,16位定时模式。T1用测ECH0脉冲长度
	TH1 = 0;		   
  TL1 = 0;
	ET1 = 1;             //允许T1中断
}
 

//void timer0_int (void) interrupt 1
//{
//	static unsigned char count_10ms = 0;
//	
//	count_10ms++;
//	
//    // 每30ms测距一次
//    if(count_10ms >= 3)
//    {
//        count_10ms = 0;
//LCD_ShowDistance(Dis);	
//    }
//	
//}


void tm1_isr() interrupt 3 using 1
{
	Timer1Overflow = 1;	//计数器1溢出标志位
	EchoPin = 0;		//超声波接收端	
}


void main(void)
{
	
	unsigned int i;
	
	//Timer0_Init();
		
	Timer1_Init();//定时0初始化
	
	EA_on;	//开中断
	
	LCD_Init();
	
	//LCD_ShowString(0, 0, "D:");
	while(1)
	{	
		
  for(i=0; i<6000; i++)
		
	TrackingControl();
		
	Dis = QXMBOT_GetDistance();//获取超声波测距距离,单位：毫米

		
		
  if(Dis < 200)
	{	
	do{
	bizhang();
	beep = 0;//鸣笛
	LCD_ShowDistance(Dis);
	Delay_Ms(100);
	Dis = QXMBOT_GetDistance();//获取超声波测距距离,单位：毫米
	}
	while(Dis <200);
	beep = 1;//静音
	  }
	
		if(IN1==0&&IN2==0&&IN3==0&&IN4==0)
	  LCD_ShowString(1, 0, "stop");
		else
		LCD_ShowString(1, 0, "run ");	

		
	 }
    
}
