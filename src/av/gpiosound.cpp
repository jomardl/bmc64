//
// gpiosound.cpp
//
// BMC64 - A bare metal Commodore emulator for Raspberry Pi
//
// This program is free software: you can redistribute it and/or modify
// it under the terms of the GNU General Public License as published by
// the Free Software Foundation, either version 3 of the License, or
// (at your option) any later version.
//
// This program is distributed in the hope that it will be useful,
// but WITHOUT ANY WARRANTY; without even the implied warranty of
// MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
// GNU General Public License for more details.
//
// You should have received a copy of the GNU General Public License
// along with this program.  If not, see <https://www.gnu.org/licenses/>.
//
// See gpiosound.h.
//

#include "gpiosound.h"

#include <circle/bcm2835.h>
#include <circle/memio.h>
#include <circle/timer.h>

// As Circle's PWM sound on the Pi 4: 125 MHz, so 2604 steps at 48 kHz.
static const unsigned ClockHz = 125000000;

static const u32 CtlEnable1 = 1 << 0, CtlRepeat1 = 1 << 2, CtlFifo1 = 1 << 5,
                 CtlClearFifo = 1 << 6, CtlMarkSpace1 = 1 << 7;
static const u32 CtlEnable2 = 1 << 8, CtlRepeat2 = 1 << 10, CtlFifo2 = 1 << 13,
                 CtlMarkSpace2 = 1 << 15;
static const u32 DmaEnable = 1u << 31;

static unsigned Range(unsigned nSampleRate) {
  return (ClockHz + nSampleRate / 2) / nSampleRate;
}

Pi4GpioSound::Pi4GpioSound(CInterruptSystem *pInterrupt, unsigned nSampleRate,
                           unsigned nChunkSize)
    // TRUE: swapped, the first word of a frame goes to channel 1 (GPIO 18).
    : CSoundBaseDevice(SoundFormatUnsigned32, Range(nSampleRate), nSampleRate, TRUE),
      m_nRange(Range(nSampleRate)), m_Clock(GPIOClockPWM),
      m_Buffers(TRUE, ARM_PWM_FIF1, DREQSourcePWM, nChunkSize, pInterrupt) {
  m_Clock.StartRate(ClockHz);
  CTimer::SimpleusDelay(2000);

  write32(ARM_PWM_RNG1, m_nRange);
  write32(ARM_PWM_RNG2, m_nRange);
  write32(ARM_PWM_CTL, CtlEnable1 | CtlFifo1 | CtlMarkSpace1 | CtlEnable2 | CtlFifo2 |
                           CtlMarkSpace2 | CtlClearFifo);
  CTimer::SimpleusDelay(2000);
}

Pi4GpioSound::~Pi4GpioSound(void) {
  write32(ARM_PWM_DMAC, 0);
  write32(ARM_PWM_CTL, 0);
  CTimer::SimpleusDelay(2000);
  m_Clock.Stop();
}

boolean Pi4GpioSound::Start(void) {
  write32(ARM_PWM_DMAC, DmaEnable | 7 << 8 | 7);
  write32(ARM_PWM_CTL, read32(ARM_PWM_CTL) & ~(CtlRepeat1 | CtlRepeat2));
  return m_Buffers.Start(ChunkCompleted, this);
}

unsigned Pi4GpioSound::ChunkCompleted(boolean bStatus, u32 *pBuffer, unsigned nChunkSize,
                                      void *pParam) {
  return bStatus ? ((Pi4GpioSound *)pParam)->GetChunk(pBuffer, nChunkSize) : 0;
}
