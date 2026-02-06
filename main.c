#include <STC8.h>
#include <OLED.h>
#include <intrins.h>
#include <math.h>
#include <Keys.h>

#define N 256              // 256点FFT
#define PI 3.141592653589793f
#define SAMPLING_RATE 10000.0f

sbit LED_R  = P7^0;
sbit LED_G  = P7^1;
sbit LED_B  = P7^2;

// 使用分离的数组存储实部和虚部
unsigned char adc_buffer[N];  // ADC采样缓存
unsigned int adc_index = 0;   // 采样索引
unsigned char fft_ready = 0;  // FFT就绪标志

unsigned char Search_Freq = N/3;

// FFT数据 - 实部和虚部分开存储
float fft_real[N];
float fft_imag[N];

// 最大幅度频率
unsigned int max_power_freq = 0;
unsigned int max_power = 0;

unsigned char fresh=0;

#define WINDOW_SIZE 15        // 频率窗大小
#define HYSTERESIS_WINDOW_SIZE 8  // 滞回判断窗口大小
#define MUSIC_THRESHOLD_HIGH 600  // 滞回阈值高
#define MUSIC_THRESHOLD_LOW 400   // 滞回阈值低
#define ENERGY_WINDOW_SIZE 3  // 能量窗大小
#define MUSIC_RATIO 0.95f      // 音乐判断比例(90%)
#define QUIET_THRESHOLD 100   // 安静阈值

unsigned int freq_window[WINDOW_SIZE];  // 频率历史窗
unsigned int hysteresis_window[HYSTERESIS_WINDOW_SIZE];  // 滞回判断窗
unsigned int energy_window[ENERGY_WINDOW_SIZE];  // 能量历史窗
unsigned int window_index = 0;           // 频率窗索引
unsigned int hys_window_index = 0;       // 滞回窗索引
unsigned int energy_window_index = 0;    // 能量窗索引
unsigned int high_freq_count = 0;        // 高频计数
bit is_music = 0;                       // 音乐标志
bit is_quiet = 0;                       // 安静标志
bit hys_state = 0;                      // 滞回状态：0=语音，1=音乐

unsigned char Key_Val,Key_Old,Key_Up;//按键专用变量
unsigned char Key_Down=0;
unsigned int Key_Slow_Down=0;//子函数减速变量

unsigned int freq_s;

/* ================= 延时函数 ================= */
void Delay100ms(void) {
    unsigned char i, j, k;
    _nop_(); _nop_();
    i = 16; j = 146; k = 177;
    do { do { while(--k); } while(--j); } while(--i);
}

void Delay1ms(void) {
    unsigned char i, j;
    _nop_(); _nop_();
    i = 22; j = 128;
    do { while(--j); } while(--i);
}

/* ================= ADC初始化 ================= */
void ADC_Init(void) {  
    P1M0 = 0x00;
    P1M1 = 0x01;        // P1.0作为ADC输入
    ADC_CONTR = 0x80;   // 开启ADC电源
    ADCCFG = 0x0F;      // ADC时钟
    EADC = 0;           // 关闭ADC中断
}

/* ================= ADC采样 ================= */
unsigned char Get_ADCResult(void) {  
    ADC_CONTR |= 0x40;        // 启动AD转换
    while((ADC_CONTR & 0x20) == 0);  // 等待转换完成
    ADC_CONTR &= 0xBF;        // 关闭AD转换
    ADC_CONTR &= 0xDF;        // 清除标志
    return ADC_RES;           // 返回8位结果
}

/* ================= 定时器0中断 ================= */
void Timer0_Isr(void) interrupt 1 {
    if(adc_index < N) {
        adc_buffer[adc_index] = Get_ADCResult();  // 采集ADC
        adc_index++;
        
        if(adc_index >= N) {
            fft_ready = 1;  // 采集完成
            adc_index = 0;
        }
    }
}

/* ================= 定时器0初始化 ================= */
void Timer0_Init(void) {  // 100us @44.2368MHz, 10kHz采样率
    AUXR |= 0x80;     // 定时器时钟1T模式
    TMOD &= 0xF0;     // 设置定时器模式
    TL0 = 0xB8;       // 设置定时初始值
    TH0 = 0xEE;       // 设置定时初始值
    TF0 = 0;          // 清除TF0标志
    TR0 = 1;          // 定时器0开始计时
    ET0 = 1;          // 使能定时器0中断
    EA = 1;           // 开启总中断
}


/* ================= FFT相关函数 ================= */
// 比特反转重排
void bit_reverse(void) {
    unsigned int i, j, k;
    float temp_real, temp_imag;
    
    j = 0;
    for(i = 0; i < N-1; i++) {
        if(i < j) {
            temp_real = fft_real[i];
            temp_imag = fft_imag[i];
            fft_real[i] = fft_real[j];
            fft_imag[i] = fft_imag[j];
            fft_real[j] = temp_real;
            fft_imag[j] = temp_imag;
        }
        k = N >> 1;
        while(k <= j) {
            j -= k;
            k >>= 1;
        }
        j += k;
    }
}

// FFT计算
void fft_compute(void) {
    int m, k, j, i;
    float angle;
    float wn_real, wn_imag, w_real, w_imag;
    float t_real, t_imag, u_real, u_imag;
	float temp;
    
    bit_reverse();
    
    for(m = 2; m <= N; m <<= 1) {
        angle = -2.0f * PI / m;
        wn_real = cos(angle);
        wn_imag = sin(angle);
        
        for(k = 0; k < N; k += m) {
            w_real = 1.0f;
            w_imag = 0.0f;
            
            for(j = 0; j < m/2; j++) {
                i = k + j;
                u_real = fft_real[i];
                u_imag = fft_imag[i];
                
                t_real = w_real * fft_real[i + m/2] - w_imag * fft_imag[i + m/2];
                t_imag = w_real * fft_imag[i + m/2] + w_imag * fft_real[i + m/2];
                
                fft_real[i] = u_real + t_real;
                fft_imag[i] = u_imag + t_imag;
                fft_real[i + m/2] = u_real - t_real;
                fft_imag[i + m/2] = u_imag - t_imag;
                
                temp = w_real;
                w_real = w_real * wn_real - w_imag * wn_imag;
                w_imag = temp * wn_imag + w_imag * wn_real;
            }
        }
    }
}

// 查找最大幅度频率
unsigned int find_max_freq(void) {
    unsigned int i, max_idx = 0;
    float max_mag = 0, mag;
    
    for(i = 1; i < Search_Freq ; i++) {  // 从1开始跳过直流分量
        mag = fft_real[i] * fft_real[i] + fft_imag[i] * fft_imag[i];
        if(mag > max_mag) {
            max_mag = mag;
            max_idx = i;
			max_power = max_mag/2000;
        }
    }
    
    // 计算频率: 索引 * 采样率/N
    return (unsigned int)(max_idx * SAMPLING_RATE / N);
}

// 准备FFT数据
void prepare_fft_data(void) {
    unsigned int i;
    float sum = 0;
	float avg;
    
    // 计算平均值（直流分量）
    for(i = 0; i < N; i++) {
        sum += adc_buffer[i];
    }
    avg = sum / N;
    
    // 填充数据并去直流
    for(i = 0; i < N; i++) {
        fft_real[i] = (float)adc_buffer[i] - avg;
        fft_imag[i] = 0.0f;
    }
}

// 更新能量窗
void update_energy_window(void) {
    static unsigned int i;
    unsigned int all_quiet = 1;
    
    // 1. 将当前能量存入窗
    energy_window[energy_window_index] = max_power;
    
    // 2. 更新窗索引
    energy_window_index = (energy_window_index + 1) % ENERGY_WINDOW_SIZE;
    
    // 3. 检查是否连续三个窗口都小于阈值
    for(i = 0; i < ENERGY_WINDOW_SIZE; i++) {
        if(energy_window[i] >= QUIET_THRESHOLD) {
            all_quiet = 0;  // 有一个窗口不安静
            break;
        }
    }
    
    // 4. 判断是否为安静状态
    is_quiet = all_quiet;
}

// 更新滞回窗口判断
void update_hysteresis_window(void) {
    static unsigned int i;
    unsigned int all_high = 1;    // 是否全高于高阈值
    unsigned int all_low = 1;     // 是否全低于低阈值
    
    // 1. 将当前频率存入滞回窗
    hysteresis_window[hys_window_index] = max_power_freq;
    
    // 2. 更新窗索引
    hys_window_index = (hys_window_index + 1) % HYSTERESIS_WINDOW_SIZE;
    
    // 3. 统计高低阈值情况
    for(i = 0; i < HYSTERESIS_WINDOW_SIZE; i++) {
        if(hysteresis_window[i] < MUSIC_THRESHOLD_HIGH) {
            all_high = 0;  // 有一个不高于高阈值
        }
        if(hysteresis_window[i] > MUSIC_THRESHOLD_LOW) {
            all_low = 0;   // 有一个不低于低阈值
        }
    }
    
    // 4. 滞回判断逻辑
    if(all_high) {
        hys_state = 1;  // 连续8个窗频率都大于600，判定为音乐
    } else if(all_low) {
        hys_state = 0;  // 连续8个窗频率都小于400，判定为语音
    }
    // 否则保持当前状态
}

// 执行FFT分析
void do_fft_analysis(void) {
    if(fft_ready) {
        fft_ready = 0;  // 清除标志
        
        // 准备数据
        prepare_fft_data();
        
        // 计算FFT
        fft_compute();
        
        // 查找最大频率
        max_power_freq = find_max_freq();
        
        // 更新能量窗
        update_energy_window();
    }
}

// 更新频率窗和统计（在每次FFT计算后调用）
void update_frequency_window(void) {
	static unsigned int i;
    // 1. 将当前最大频率存入窗
    freq_window[window_index] = max_power_freq;
    
    // 2. 更新窗索引
    window_index = (window_index + 1) % WINDOW_SIZE;
    
    // 3. 重新统计高频数量(>300Hz)
    high_freq_count = 0;
    for(i = 0; i < WINDOW_SIZE; i++) {
        if(freq_window[i] > 300) {  // 原有的300Hz阈值
            high_freq_count++;
        }
    }
    
    // 4. 更新滞回窗口
    update_hysteresis_window();
    
    // 5. 如果滞回状态为音乐，则直接判定为音乐
    if(hys_state) {
        is_music = 1;  // 滞回判断为音乐
    } else {
        // 否则使用原有的比例判断
        if(high_freq_count * 100 > WINDOW_SIZE * MUSIC_RATIO * 100) {
            is_music = 1;  // 音乐
        } else {
            is_music = 0;  // 人声
        }
    }
}

void Basic_show()
{
	OLED_P8x16Str(0, 0, "Wave:", 5);
    OLED_P8x16Str(0, 2, "      Hz", 8);
	OLED_P8x16Str(0, 4, "      Power", 11);
}

/* ================= 初始化能量窗 ================= */
void init_energy_window(void) {
    unsigned int i;
    for(i = 0; i < ENERGY_WINDOW_SIZE; i++) {
        energy_window[i] = 0;  // 初始化为0
    }
    is_quiet = 1;  // 初始状态设为安静
}

/* ================= 初始化滞回窗 ================= */
void init_hysteresis_window(void) {
    unsigned int i;
    for(i = 0; i < HYSTERESIS_WINDOW_SIZE; i++) {
        hysteresis_window[i] = 0;  // 初始化为0
    }
    hys_state = 0;  // 初始状态为语音
}

void LED_Color(unsigned char num) {
		if(num == 1)
		{
			LED_R = 1;
			LED_G = 0;
			LED_B = 0;
		}
		else if(num == 2)
		{
			LED_R = 0;
			LED_G = 1;
			LED_B = 0;
		}
		else
		{
			LED_R = 0;
			LED_G = 0;
			LED_B = 1;
		}
}

void mode_choose(void)
{
	if(Key_Read() == 1 )
	{
		Search_Freq = N/2;
	  OLED_P8x16Str(0, 6, "            1", 13);
	}

	else if(Key_Read() == 2 )
	{
		Search_Freq = N/5;
		OLED_P8x16Str(0, 6, "            2", 13);
	}
}


void Timer1_Isr(void) interrupt 3
{
		if((++Key_Slow_Down)==10)
		{	
			mode_choose();
			Key_Slow_Down=0;
		}
}

void Timer1_Init(void)		//10毫秒@44.2368MHz
{
	AUXR &= 0xBF;			//定时器时钟12T模式
	TMOD &= 0x0F;			//设置定时器模式
	TL1 = 0x00;				//设置定时初始值
	TH1 = 0x70;				//设置定时初始值
	TF1 = 0;				//清除TF1标志
	TR1 = 1;				//定时器1开始计时
	ET1 = 1;				//使能定时器1中断
}

void Wave_judge(void)
{
	if(Search_Freq == N/2)
	{
		if(max_power>=600 && max_power<=800)
			OLED_P8x16Str(0, 0, "        square  ", 16);
		if(max_power>=200 && max_power<=300)
			OLED_P8x16Str(0, 0, "        sine    ", 16);
		if(max_power>=100 && max_power<200)
			OLED_P8x16Str(0, 0, "        sawtooth", 16);
	}
}

/* ================= 主函数 ================= */
void main(void) {
	
	 	//P7口设为强推挽输出
		P7M1 = 0x00;
		P7M0 = 0xFF;
	
		P7=0x00;
    Timer0_Init();  // 初始化定时器
    ADC_Init();     // 初始化ADC
    OLED_Init();    // 初始化OLED
    Delay100ms();
    Key_Init();
    OLED_CLS();
	  Timer1_Init();
    
    // 初始化能量窗
    init_energy_window();
    // 初始化滞回窗
    init_hysteresis_window();
    
    Basic_show();
    
    while(1) {

        do_fft_analysis();  // 执行FFT分析
        
        // 更新频率窗
        update_frequency_window();
        
        // 判断是否安静
        if(is_quiet) {  // 连续三个窗能量小于100
            fresh = 1;
            OLED_P8x16Str(0, 2, "  --", 4);
            OLED_P8x16Str(0, 6, "     Quiet  ", 12);
						LED_Color(2);
        } else {
            fresh = 0;
            // 有声音，判断类型
            if(is_music) {
                OLED_P8x16Str(40, 6, " Music   ", 9);
								LED_Color(1);
            } else {
                OLED_P8x16Str(40, 6, " Voice   ", 9);
								LED_Color(3);
            }
            Basic_show();
        }
        
        // 显示频率
        if(fresh == 0) {
						freq_s = max_power_freq/100*100;
						
            OLED_ShowUInt(0, 2, max_power_freq);
						if(Search_Freq == N/2)
						{
							Wave_judge();
							OLED_ShowUInt(0, 2, freq_s);
						}
        }
        
        OLED_ShowUInt(0, 4, max_power);
    }
}