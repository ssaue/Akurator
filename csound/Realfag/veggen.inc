opcode DistGain, k, kkkkk
    kX, kY, kSpkX, kSpkY, kRolloff xin
    kDist = sqrt((kX - kSpkX)^2 + (kY - kSpkY)^2)
    kGain = 1 / (1 + (kDist * kRolloff)^2)
    xout kGain
endop

instr Veggen
		iBusID = p4
		iChID = p5
		iFilLen filelen p6
		p3	= iFilLen
		
		iChangeInterval = 7
		iFreq init p7 / iChangeInterval
				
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
		kamp = gkChVol[iChID] * gkChFade[iChID] * gkBusVol[iBusID] * gkBusFade[iBusID] * 0.5
		a1 soundin p6
		denorm a1
		aSnd = kamp * a1
		
    kX1 = 0.0
    kY1 = -1.0   ; Bottom center
    kX2 = -1.0
    kY2 = -0.33  ; Lower mid left
    kX3 = 1.0
    kY3 = 0.33   ; Higher mid right
    kX4 = -1.0
    kY4 = 1.0  ; Top left

    ; Random trajectory scaled by iTrajSpeed (p6)
    ; Uses a +/- 30% organic speed window around iTrajSpeed so motion stays natural
    kAngle  rspline -3.14159, 3.14159, iFreq * 0.7, iFreq * 1.3
    kRadius rspline 0.0, 0.95, iFreq * 0.8, iFreq * 1.4
    
    kSrcX = kRadius * cos(kAngle)
    kSrcY = kRadius * sin(kAngle)

    ; Perceptual Elevation Cue (Filter brightness + height gain compensation)
    kElevFreq = 600 + ((kSrcY + 1) * 0.5) * 2900
    aFilt moogladder aSnd, kElevFreq, 0.25
    kHeightBoost = 1 + ((kSrcY + 1) * 0.2)
    aFilt = aFilt * kHeightBoost

    ; Distance-based gains & power normalization
    kRolloff = 2.8
    kG1 DistGain kSrcX, kSrcY, kX1, kY1, kRolloff
    kG2 DistGain kSrcX, kSrcY, kX2, kY2, kRolloff
    kG3 DistGain kSrcX, kSrcY, kX3, kY3, kRolloff
    kG4 DistGain kSrcX, kSrcY, kX4, kY4, kRolloff

    kNorm = sqrt(kG1^2 + kG2^2 + kG3^2 + kG4^2)
    a1 = aFilt * (kG1 / kNorm)
    a2 = aFilt * (kG2 / kNorm)
    a3 = aFilt * (kG3 / kNorm)
    a4 = aFilt * (kG4 / kNorm)

    ; Mix into the 5 named software buses
    chnmix a1, "vegg_1"
    chnmix a2, "vegg_2"
    chnmix a3, "vegg_3"
    chnmix a4, "vegg_4"
endin
