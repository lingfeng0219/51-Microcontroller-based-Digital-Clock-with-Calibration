#include<reg51.h>
#define uint unsigned int
#define uchar unsigned char
sbit dula = P2^6;//段选：数码管显示什么内容
sbit wela = P2^7;//位选：哪个数码管显示
sbit key0=P3^4;
sbit key1=P3^5;
sbit key2=P3^6;
uchar code table[] = { 0x3f,0x06,0x5b,0x4f,0x66,0x6d,0x7d,0x07,0x7f,0x6f };
uchar t1 = 0, t2 = 0, t3 = 0, h1 = 0, h2 = 0, s1 = 0, s2 = 0, m1 = 0, m2 = 0, a = 0;//a 定时器中断标志
void delay(uint z)//软件延时
{
	uint x, y;
	for (x = 30; x > 0; x--)
		for (y = z; y > 0; y--);
}
void fenli()
{
	h1 = t1 / 10;
	h2 = t1 % 10;
	m1 = t2 / 10;
	m2 = t2 % 10;
	s1 = t3 / 10;
	s2 = t3 % 10;
}
void display(uchar h1, uchar h2, uchar m1, uchar m2, uchar s1, uchar s2)
{
	dula = 1;
	P0 = table[h1];
	dula = 0;
	P0 = 0xff;//消影
	wela = 1;
	P0 = 0xfe;
	wela = 0;
	delay(2);

	dula = 1;
	P0 = table[h2];
	dula = 0;
	P0 = 0xff;
	wela = 1;
	P0 = 0xfd;
	wela = 0;
	delay(2);

	dula = 1;
	P0 = table[m1];
	dula = 0;
	P0 = 0xff;
	wela = 1;
	P0 = 0xfb;
	wela = 0;
	delay(2);

	dula = 1;
	P0 = table[m2];
	dula = 0;
	P0 = 0xff;
	wela = 1;
	P0 = 0xf7;
	wela = 0;
	delay(2);

	dula = 1;
	P0 = table[s1];
	dula = 0;
	P0 = 0xff;
	wela = 1;
	P0 = 0xef;
	wela = 0;
	delay(2);

	dula = 1;
	P0 = table[s2];
	dula = 0;
	P0 = 0xff;
	wela = 1;
	P0 = 0xdf;
	wela = 0;
	delay(2);
}
void init()
{
	TMOD = 0x01;// 16位定时器0的工作状态
	TH0 = (65535 - 46080) / 256;//寄存器高8位
	TL0 = (65535 - 46080) % 256;//寄存器低8位
	EA = 1;	 //总中断打开
	ET0 = 1; //开启定时器0中断
	TR0 = 1; //开启定时器0
}
void key()
{
		if(key0==0)
		{
			delay(10);
			if(key0==0)
			{
				while(!key0);//松手检测
				t1++;
				if(t1==24)
					t1=0;
					a=0;
					TH0 = (65535 - 46080) / 256;
			        TL0 = (65535 - 46080) % 256;
			}
		}
			if(key1==0)
		{
			delay(10);
			if(key1==0)
			{
				while(!key1);
				t2++;
				if(t2>=60)
					t2=0;
				a=0;
				TH0=(65535-46080)/256;
				TL0=(65535-46080)/256;	
			}
		}
		if(key2==0)
		{
			delay(10);
			if(key2==0)
			{
				t3=0;
				a=0;
				TH0=(65535-46080)/256;
				TL0=(65535-46080)/256;

			}
		}
}				


void main()
{
	init();
	while (1)
	{
		key();
		if (a == 20)
		{
			a = 0;//时间到1s清零a，否则死循环
			t3++;
			if (t3 == 60)
			{
				t3 = 0;
				t2++;
				if (t2 == 60)
				{
					t2 = 0;
					t1++;
					if (t1 == 24)
						t1 = 0;
				}
			}
		}
		fenli();
		display(h1, h2, m1, m2, s1, s2);
	}
}
void timer0() interrupt 1
{
	TH0 = (65535 - 46080) / 256;
	TL0 = (65535 - 46080) % 256;
	a++;
}
