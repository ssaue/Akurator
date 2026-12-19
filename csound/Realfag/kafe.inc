instr Kafe
		iBusID = p4
		iChID = p5
		iFilLen filelen p6
		p3	= iFilLen
	
		iCircleDuration = 5
		kFreq init p7 / iCircleDuration
				
		if (gkChStop[iChID] < 1) kgoto cont1
				turnoff

cont1: 
		krel init 0	
		krel release
		if (krel < 1) kgoto cont2
			 ktrig init 1
			 OSCsend	 ktrig, "127.0.0.1", giOSCsend, "/finished", "i", iChID
			 ktrig = 0

cont2:
		kamp = gkChVol[iChID] * gkChFade[iChID] * gkBusVol[iBusID] * gkBusFade[iBusID]
		a1 soundin p6
		denorm a1
		aSnd = kamp * a1
		
		iphs   random 0, 1            ; Pick random start phase (0.0 to 1.0)
    kAzim  phasor kFreq, iphs     ; Start at iphs and wrap 0..1 continuously
    kAzim = kAzim * 360           ; Convert to 0..360 degrees (clockwise)

    ; Distribute to 3 Channels ---
		aRL, aC, aRR  vbap aSnd, kAzim, 0, 0, 2

    chnmix aRL, "rom3_1"
    chnmix aC, "rom3_2"
    chnmix aRR, "rom3_3"

endin
