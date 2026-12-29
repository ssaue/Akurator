<CsoundSynthesizer>
<CsOptions>
-odac0
</CsOptions>
<CsInstruments>
  
sr = 44100
ksmps = 32
nchnls = 24
0dbfs = 1

instr 1
  ; --- 1. SUBRANGE PARAMETERS ---
  iStart   = int(p4)              ; First channel to test (1–24)
  iEnd     = int(p5)              ; Last channel to test (1–24)
  iStepDur = (p6 > 0) ? p6 : 0.8  ; Duration per speaker in sec (default 0.8s)

  iNumSteps = abs(iEnd - iStart) + 1
  iLoopDur  = iNumSteps * iStepDur
  iDir      = (iEnd >= iStart) ? 1 : -1

  ; --- 2. AUDIO SOURCE ---
  aTest pinker
  aTest *= 0.05

  ; --- 3. CONTINUOUS LOOP STEPPER ---
  ; Phasor ramps 0 -> 1 repeatedly every iLoopDur seconds
  kPhs phasor (1 / iLoopDur)
  
  ; Scale phasor to the number of steps and offset from iStart
  kStepOffset = int(kPhs * iNumSteps)
  kChan = iStart + (kStepOffset * iDir)

  ; --- 4. CLICK-FREE PULSE ENVELOPE ---
  ; Triggers on initial start (kInit) and whenever kChan changes
  kInit init 1
  kTrig changed kChan
  if (kTrig == 1 || kInit == 1) then
    kInit = 0
    reinit env_reset
  endif

env_reset:
  aEnv linseg 0, 0.01, 1, iStepDur - 0.02, 1, 0.01, 0
  rireturn

  ; Print active channel number to console
  printk2 kChan

  ; --- 5. OUTPUT ROUTING ---
  outch kChan, aTest * aEnv
endin

</CsInstruments>

<CsScore>
; Syntax: i 1  start_time  duration(-1 = infinite)  start_chan  end_chan  [step_sec]

; Loop continuously over channels 9 through 16 at 0.8s per speaker
i 1 0 -1 1 8 0.8
f 0 z ; run "forever"
e

; Other examples (uncomment one to use):
; i 1 0 -1 1 24 0.5    ; Loop all 24 speakers quickly (0.5s each)
; i 1 0 -1 12 5 1.0    ; Loop backward from channel 12 down to 5
; i 1 0 -1 4 4 1.0     ; Pulse a single speaker (channel 4) repeatedly
</CsScore>
</CsoundSynthesizer>



<bsbPanel>
 <label>Widgets</label>
 <objectName/>
 <x>0</x>
 <y>0</y>
 <width>0</width>
 <height>0</height>
 <visible>true</visible>
 <uuid/>
 <bgcolor mode="background">#ffffff</bgcolor>
 <foreground>#202020</foreground>
</bsbPanel>
