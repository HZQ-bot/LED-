//<<AICUBE_USER_HEADER_REMARK_BEGIN>>
////////////////////////////////////////
// ՚Ջͭݓԃۧτݾͷ˵ķхϢ  
// τݾĻԆ: main.c
// τݾĨ˶: 
// τݾѦѾ: V1.0
// ўل݇¼:
//   1. (2026-12-01) Դݨτݾ
////////////////////////////////////////
//<<AICUBE_USER_HEADER_REMARK_END>>


#include "config.h"                     //ĬɏӑѼڬstdio.hbintrins.hֈͷτݾ


//<<AICUBE_USER_INCLUDE_BEGIN>>
// ՚ՋͭݓԃۧͷτݾѼڬ  
//<<AICUBE_USER_INCLUDE_END>>


//<<AICUBE_USER_GLOBAL_DEFINE_BEGIN>>
// ՚ՋͭݓԃۧȫߖҤ֨ӥbԃ۪ۧ֨ӥӔܰگ˽ʹķ  
//<<AICUBE_USER_GLOBAL_DEFINE_END>>




////////////////////////////////////////
// ЮĿ׷گ˽
// ɫࠚӎ˽: Ϟ
// گ˽׵ܘ: Ϟ
////////////////////////////////////////
void main(void)
{
    //<<AICUBE_USER_MAIN_INITIAL_BEGIN>>
    // ՚Ջͭݓԃۧ׷گ˽Եʼۯպë  
    //<<AICUBE_USER_MAIN_INITIAL_END>>

    SYS_Init();

    //<<AICUBE_USER_MAIN_CODE_BEGIN>>
    // ՚Ջͭݓ׷گ˽אՋѐһՎքԃۧպë  
    //<<AICUBE_USER_MAIN_CODE_END>>

    while (1)
    {
        //<<AICUBE_USER_MAIN_LOOP_BEGIN>>
        // ՚Ջͭݓ׷گ˽אԃۧ׷ѭ۷պë  
        //<<AICUBE_USER_MAIN_LOOP_END>>
    }
}

////////////////////////////////////////
// ϵͳԵʼۯگ˽
// ɫࠚӎ˽: Ϟ
// گ˽׵ܘ: Ϟ
////////////////////////////////////////
void SYS_Init(void)
{
    EnableAccessXFR();                  //ʹŜ؃ϊ)չXFR
    AccessCodeFastest();                //ʨ׃خ̙ࠬ׈؃ϊԌѲպë
    AccessIXramSpeed(1);                //ʨ׃؃ϊŚҿXDATAք̙׈èɧڻһʹŜDMAìࠉݫӎ˽ʨ׃Ϊ0é
    IAP_SetTimeBase();                  //ʨ׃IAPֈսӎ˽,Ӻʺ1usʱܹ

    //<<AICUBE_USER_PREINITIAL_CODE_BEGIN>>
    // ՚ՋͭݓԃۧԤԵʼۯպë  
    //<<AICUBE_USER_PREINITIAL_CODE_END>>

    PORT1_Init();                       //P1ࠚԵʼۯ
    ADC_Init();                         //ADCԵʼۯ

    //<<AICUBE_USER_INITIAL_CODE_BEGIN>>
    // ՚ՋͭݓԃۧԵʼۯպë  
    //<<AICUBE_USER_INITIAL_CODE_END>>
}

////////////////////////////////////////
// ΢īғʱگ˽
// ɫࠚӎ˽: us (ʨ׃ғʱք΢īֵ)
// گ˽׵ܘ: Ϟ
////////////////////////////////////////
void delay_us(uint16_t us)
{
    do
    {
        NOP(18);                        //(MAIN_Fosc + 500000) / 1000000 - 6
    } while (--us);
}


////////////////////////////////////////
// ہīғʱگ˽
// ɫࠚӎ˽: ms (ʨ׃ғʱքہīֵ)
// گ˽׵ܘ: Ϟ
////////////////////////////////////////
void delay_ms(uint16_t ms)
{
    uint16_t i;

    do
    {
        i = MAIN_Fosc / 6000;
        while (--i);
    } while (--ms);
}

////////////////////////////////////////
// P1ࠚԵʼۯگ˽
// ɫࠚӎ˽: Ϟ
// گ˽׵ܘ: Ϟ
////////////////////////////////////////
void PORT1_Init(void)
{
    SetP1nInitLevelHigh(PIN_ALL);       //ʨ׃P1Եʼۯ֧ƽ
    SetP1nQuasiMode(PIN_7 | PIN_6 | PIN_5 | PIN_4 | PIN_3 | PIN_2 | PIN_0); //ʨ׃P1.7,P1.6,P1.5,P1.4,P1.3,P1.2,P1.0Ϊ׼˫вࠚģʽ
    SetP1nHighZInputMode(PIN_1);        //ʨ׃P1.1Ϊٟبˤɫģʽ

    DisableP1nPullUp(PIN_ALL);          //ژҕP1Śҿʏ-֧ب
    EnableP1nSchmitt(PIN_ALL);          //ʹŜP1ʩĜ͘ԥע
    SetP1nSlewRateNormal(PIN_ALL);      //ʨ׃P1һѣ׭ת̙׈
    SetP1nDrivingNormal(PIN_ALL);       //ʨ׃P1һѣȽ֯Ŝf
    SetP1nDigitalInput(PIN_ALL);        //ʹŜP1˽ؖхۅˤɫ٦Ŝ

    //<<AICUBE_USER_PORT1_INITIAL_BEGIN>>
    // ՚ՋͭݓԃۧԵʼۯպë  
    //<<AICUBE_USER_PORT1_INITIAL_END>>
}

////////////////////////////////////////
// ADCԵʼۯگ˽
// ɫࠚӎ˽: Ϟ
// گ˽׵ܘ: Ϟ
////////////////////////////////////////
void ADC_Init(void)
{
    ADC_SetClockDivider(0);             //ʨ׃ADCʱד
    ADC_ResultRightAlign();             //ʨ׃ADCޡڻԒהǫ(12λޡڻ)
    ADC_DisableRepeatConv();            //ژҕADCؔ֯טشתۻ٦Ŝ

    ADC_SetCSSetupCycles(ADC_STPCYC);   //ʨ׃ADCͨրѡձݨbʱݤ
    ADC_SetCSHoldCycles(ADC_HLDCYC);    //ʨ׃ADCͨրѡձѣԖʱݤ
    ADC_SetSampleDutyCycles(ADC_SMPCYC); //ʨ׃ADCͨրӉҹʱݤ


    ADC_ActiveChannel(1);               //ѡձADCͨր
    ADC_Enable();                       //ʹŜADC٦Ŝ

    //<<AICUBE_USER_ADC_INITIAL_BEGIN>>
    // ՚ՋͭݓԃۧԵʼۯպë  
    //<<AICUBE_USER_ADC_INITIAL_END>>
}

////////////////////////////////////////
// ܱȡADCתۻޡڻگ˽
// ɫࠚӎ˽: ch (ADCͨրѡձ)
// گ˽׵ܘ: ADCתۻޡڻ
////////////////////////////////////////
uint16_t ADC_Convert(uint8_t ch)
{
    uint16_t res;                       //֨ӥѣզADCޡڻքҤ

    ADC_ActiveChannel(ch);              //ѡձADCͨր
    ADC_Start();                        //ߪʼADCתۻ
    while (!ADC_CheckFlag());           //ֈսADCתۻΪԉ
    ADC_ClearFlag();                    //ȥԽADCתۻΪԉא׏Ҫ־
    res = ADC_ReadResult();             //ׁȡADCתۻޡڻ

    return res;                         //׵ܘADCޡڻ
}



//<<AICUBE_USER_FUNCTION_IMPLEMENT_BEGIN>>
// ՚Ջͭݓԃۧگ˽ʵЖպë  
//<<AICUBE_USER_FUNCTION_IMPLEMENT_END>>


