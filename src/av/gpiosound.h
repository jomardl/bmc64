//
// gpiosound.h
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
// Analog sound on GPIO 18 and 19 of the Pi 4 and 400, for adapters that take
// it from the GPIO header next to DPI video, like the RGB-Pi SCART cable.
//
// Circle's CPWMSoundBaseDevice can't be used: on these boards it drives PWM1,
// the headphone jack's. GPIO 18 and 19 are PWM0's two channels (ALT5, set in
// ViceScreenApp::SetupGPIOForDPI()). The register set-up is that of Circle's
// lib/sound/pwmsoundbasedevice.cpp, Copyright (C) 2016-2026 R. Stange
// <rsta2@gmx.net>, GPL 3 or later.
//
// Left goes to GPIO 19 and right to GPIO 18: the cable takes 19 to SCART pin 6
// (left in) and 18 to pin 2 (right in).
//

#ifndef BMC64_AV_GPIOSOUND_H_
#define BMC64_AV_GPIOSOUND_H_

#include <circle/gpioclock.h>
#include <circle/interrupt.h>
#include <circle/sound/dmasoundbuffers.h>
#include <circle/sound/soundbasedevice.h>
#include <circle/types.h>

class Pi4GpioSound : public CSoundBaseDevice {
public:
  // CHUNK_SIZE as for CPWMSoundBaseDevice: words per DMA buffer, two a frame.
  Pi4GpioSound(CInterruptSystem *pInterrupt, unsigned nSampleRate, unsigned nChunkSize);
  ~Pi4GpioSound(void);

  int GetRangeMin(void) const override { return 0; }
  int GetRangeMax(void) const override { return (int)m_nRange - 1; }

  boolean Start(void) override;
  void Cancel(void) override { m_Buffers.Cancel(); }
  boolean IsActive(void) const override { return m_Buffers.IsActive(); }

private:
  static unsigned ChunkCompleted(boolean bStatus, u32 *pBuffer, unsigned nChunkSize,
                                 void *pParam);

  unsigned m_nRange;
  CGPIOClock m_Clock;
  CDMASoundBuffers m_Buffers;
};

#endif
