// PIDController.cpp
#include "StdAfx.h"
#include "PIDController.h"
#include <algorithm>

CPIDController::CPIDController()
    : m_kp(0.0f)
    , m_ki(0.0f)
    , m_kd(0.0f)
    , m_lastError(0.0f)
    , m_integral(0.0f)
    , m_outputMin(-1.0f)
    , m_outputMax(1.0f)
    , m_isInitialized(false)
{
}

CPIDController::~CPIDController()
{
}

