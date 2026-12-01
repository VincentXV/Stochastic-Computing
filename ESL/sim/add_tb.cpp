#include <stdio.h>
#include <stdlib.h>
#include <numeric>
#include "Vadder.h"
#include "verilated_vcd_c.h"

// compile: $ verilator --cc -Wall -Wno-fatal --exe sim/add_tb.cpp --build --trace --top-module adder -f filelist.f -CFLAGS "-std=c++17"

vluint64_t main_time = 0;                        // 模擬計時器
int time_len = 512 + 4;                          // 模擬時間長度
int bit_len = 8;                                 // 模擬輸入位元長度

double sc_time_stamp(int len)
{
    return (double)(main_time % len);
}

int main(int argc, char **argv){
    Verilated::commandArgs(argc, argv);     // 解析 command line 參數
    Verilated::traceEverOn(true);           // 開啟 trace 功能

    VerilatedVcdC* tfp = new VerilatedVcdC; // 建立 trace wave 物件
    Vadder* top = new Vadder;                   // 建立模組實例
    top -> trace(tfp, 0);                   // 將模組訊號掛載到波形物件上，0 表示記錄所有層級
    tfp -> open("wave.vcd");                // 開啟波形檔案

    int cnt_t = 0;
    int cnt_u = 0;

    // 初始化訊號
    top -> clk = 0;                         // 時鐘初始值
    top -> rst = 1;                         // 重置訊號初始值
    top->bn_p = 0xC0;                       // -64
    top->bn_q = 0x40;                       // +64
    top->bn_r = 0x20;                       // +32
    top->bn_s = 0x40;                       // +64
    top -> eval();                          // 計算模組內部訊號狀態
    tfp -> dump(main_time);                 // 記錄波形資料
    main_time++;                            // 時間遞增

    top -> clk = !top -> clk;               // 時鐘翻轉
    top -> eval();                          // 計算模組內部訊號狀態
    tfp -> dump(main_time);                 // 記錄波形資料
    main_time++;                            // 時間遞增

    top -> clk = !top -> clk;               // 時鐘翻轉
    top -> rst = 0;                         // 重置訊號釋放
    top -> eval();                          // 計算模組內部訊號狀態
    tfp -> dump(main_time);                 // 記錄波形資料
    main_time++;                            // 時間遞增

    top -> clk = !top -> clk;               // 時鐘翻轉
    top -> eval();                          // 計算模組內部訊號狀態
    tfp -> dump(main_time);                 // 記錄波形資料
    main_time++;                            // 時間遞增

    while( sc_time_stamp(time_len + 1) < time_len && !Verilated::gotFinish() ){
        top -> clk = !top -> clk;           // 時鐘翻轉
        top -> eval();                      // 計算模組內部訊號狀態

        if(top->clk == 1){
            if(top->t)
                cnt_t++;
            if(top->u)
                cnt_u++;
        }


        tfp -> dump(main_time);             // 記錄波形資料
        main_time++;                        // 時間遞增
    }

    printf("-------------------------------------------\n");
    printf("模擬結束\n");
    printf("In unipolar:\n");
    printf("t: %d/%d, u: %d/%d\n", cnt_t, (1 << bit_len), cnt_u, (1 << bit_len));

    int act_t = (2 * cnt_t) - (1 << bit_len);
    int act_u = (2 * cnt_u) - (1 << bit_len);
    int g_act = std::gcd(abs(act_t), abs(act_u));
    if (g_act == 0) g_act = 1;
    if (act_u < 0) { act_t = -act_t; act_u = -act_u; }

    printf("In bipolar:\n");
    printf("t: %d/%d, u: %d/%d\n", act_t, (1 << bit_len), act_u, (1 << bit_len));
    printf("實際 out* = %d/%d\n", act_t / g_act, act_u / g_act);

    int p_val = (int8_t)top->bn_p;
    int q_val = (int8_t)top->bn_q;
    int r_val = (int8_t)top->bn_r;
    int s_val = (int8_t)top->bn_s;

    int theo_t = p_val * s_val + r_val * q_val;
    int theo_u = q_val * s_val;
    int g_theo = std::gcd(abs(theo_t), abs(theo_u));
    if (g_theo == 0) g_theo = 1;
    if (theo_u < 0) { theo_t = -theo_t; theo_u = -theo_u; }

    printf("理論值:\n");
    printf("理論 out* = %d/%d\n", theo_t / g_theo, theo_u / g_theo);

    top -> final();                         // 模組結束前的清理工作
    tfp -> close();                         // 關閉波形檔案
    delete tfp;                             // 釋放 trace wave 物件
    delete top;                             // 釋放模組實例
    return 0;
}