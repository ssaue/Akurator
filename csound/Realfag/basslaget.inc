instr Bass
		iBusID = p4
		iChID = p5
		iFilLen filelen p6
		iRoom = p7
		p3	= iFilLen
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
		kamp = gkChVol[iChID] * gkChFade[iChID] * gkBusVol[iBusID] * gkBusFade[iBusID] * 0.5
		a1,a2 soundin p6
		denorm a1,a2
		a1 = kamp * a1
		a2 = kamp * a2
		
		if iRoom==1 then
  		  chnmix		a1, "rom1_1"
		  chnmix		a2, "rom1_2"
		  chnmix		a1, "rom1_3"
		  chnmix		a2, "rom1_4"
		elseif iRoom==2 then
  		  chnmix		a1, "rom2_1"
		  chnmix		a2, "rom2_2"
		  chnmix		a1, "rom2_3"
		  chnmix		a2, "rom2_4"
		else
  		  chnmix		a1, "rom3_1"
		  chnmix		a2, "rom3_2"
		  chnmix		a1, "rom3_3"
		endif
		
endin
