//-------------------------------------------------------------
// File : ChargeProtection.h
// Author : JongOh Kim + ChatGPT
// Date : 2026-10-09
// Project : SVEMS
// Version : 0.8.6
// Description : ChargeProtection
//-------------------------------------------------------------

#pragma once

class ChargeProtection
{
public:
    static void Begin();
    static void Update();

    // 현재 충전 차단 상태 조회
    static bool IsInhibited();

private:
    static bool s_inhibit;
    static bool s_overVoltageLatched;
};