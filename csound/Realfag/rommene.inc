instr Rommene
		iBusID = p4
		iChID = p5
		iFilLen filelen p6
		p3	= iFilLen

		iRoom = p7
    iRoomNum = (iRoom == 1) ? iRoom : 2
		
		iCircleDuration = 20
		kFreq init p8 / iCircleDuration
				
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

    ; Distribute to 4 Channels ---
		aFL, aFR, aRR, aRL  vbap aSnd, kAzim, 0, 0, 1

    Schan1 sprintf "rom%d_1", iRoomNum
    Schan2 sprintf "rom%d_2", iRoomNum
    Schan3 sprintf "rom%d_3", iRoomNum
    Schan4 sprintf "rom%d_4", iRoomNum

    chnmix aFL, Schan1
    chnmix aFR, Schan2
    chnmix aRR, Schan3
    chnmix aRL, Schan4

endin
