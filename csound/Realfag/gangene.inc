instr Gangene
		iBusID = p4
		iChID = p5
		iFilLen filelen p6
		p3	= iFilLen
		
		iOneWayDuration = 30
		kFreq init p7 / (2 * iOneWayDuration)
				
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
		kamp = gkChVol[iChID] * gkChFade[iChID] * gkBusVol[iBusID] * gkBusFade[iBusID] * 10.0
		a1 soundin p6
		denorm a1
		aSnd = kamp * a1
		
    ; Back-and-Forth Trajectory (Frequency in Hz) ---
    iphs   random 0, 1                  ; Random start phase (0..1) at note init
    kphase phasor kFreq, iphs           ; Starts at iphs and wraps 0..1 at kfreq Hz
    kpos   = 1 - abs(2 * kphase - 1)    ; Folds into 0 -> 1 -> 0 (Speaker 1 -> 8 -> 1)
  
    ; Calculate Equal-Power Gains for 8 Speakers ---
    kindex = kpos * 7
    kGains[] init 8
  
    kch = 0
    while kch < 8 do
      kdist = abs(kindex - kch)
      kGains[kch] = (kdist < 1.0) ? cos(kdist * $M_PI_2) : 0
      kch += 1
    od  

    ; Apply Gains & Mix into Named Buses ---
    a1 = aSnd * kGains[0]
    a2 = aSnd * kGains[1]
    a3 = aSnd * kGains[2]
    a4 = aSnd * kGains[3]
    a5 = aSnd * kGains[4]
    a6 = aSnd * kGains[5]
    a7 = aSnd * kGains[6]
    a8 = aSnd * kGains[7]
  		
		chnmix		a1, "gang_1"
		chnmix		a2, "gang_2"
		chnmix		a3, "gang_3"
		chnmix		a4, "gang_4"
		chnmix		a5, "gang_5"
		chnmix		a6, "gang_6"
		chnmix		a7, "gang_7"
		chnmix		a8, "gang_8"

endin
