instr Rommene
		iBusID = p4
		iChID = p5
		iFilLen filelen p6
		p3	= iFilLen
	
		iCircleDuration = 20
		kFreq init p7 / iCircleDuration
				
		if (gkChStop[iChID] < 1) kgoto continue
				turnoff

continue: 
		krel init 0	
		krel release
		if (krel < 1) kgoto cont
			 ktrig init 1
			 OSCsend	ktrig, "127.0.0.1", giOSCsend, "/finished", "i", iChID
			 ktrig = 0

cont:
		kamp = gkChVol[iChID] * gkChFade[iChID] * gkBusVol[iBusID] * gkBusFade[iBusID]
		a1 soundin p6
		denorm a1
		aSnd = kamp * a1
		
		iphs   random 0, 1            ; Pick random start phase (0.0 to 1.0)
    kazim  phasor kfreq, iphs     ; Start at iphs and wrap 0..1 continuously
    kazim = kazim * 360           ; Convert to 0..360 degrees (clockwise)

    ; Distribute to 3 Channels ---
		aRL, aC, aRR  vbap aSnd, kAzim, 0, 0, 2

    chnmix aRL, "rom3_1"
    chnmix aC, "rom3_2"
    chnmix aRR, "rom3_4"

endin
