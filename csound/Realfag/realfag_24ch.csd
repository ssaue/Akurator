<CsoundSynthesizer>
<CsOptions>
-odac0
</CsOptions>
<CsInstruments>

sr 	= 	44100
ksmps 	= 	32
nchnls 	= 	24
0dbfs = 1

seed 0

; The number of buffers - this number must be large enough for the project!
; TODO: Investigate whether this can be set accurately through an init procedure instead
giChannels init 30
giBuses init 10

gkChVol[] init giChannels
gkChFade[] init giChannels
gkChStop[] init giChannels 

gkBusVol[] init giBuses
gkBusFade[] init giBuses

giOSCreceive init 8001
giOSCsend	 init 9001

gi_osc_handle OSCinit giOSCreceive

; VBAP
; "Glassrom (sirkulær forflytning"
vbaplsinit 2.01, 4, -45, 45, 135, -135 

; "Kafe (sirkulær forflytning)"
vbaplsinit 2.02, 3, -120, 0, 120

alwayson "Listener"
alwayson "Outputfilters"

instr Listener
  kBusID init 0
  kChID init 0
  kArg1 init 0
  kArg2 init 0
  Sfile	= ""
 
next:

  ; Check for new messages
  kosc_count OSCcount
  if (kosc_count == 0) kgoto end

  ; Bass layer. Parameters: Audio file path and room (1 - 3)
  kk OSClisten gi_osc_handle, "/play/bass", "iisf", kBusID, kChID, Sfile, kArg1
  if (kk == 1 && kBusID < giBuses && kChID < giChannels) then
    kRoom = int(kArg1)
		String sprintfk "i \"Bass\" 0 1 %d %d \"%s\" %d", kBusID, kChID, Sfile, kRoom
    printks("%s\n", 1, String)
		scoreline String, 1
    kgoto next
  endif

  ; Distribution hallway. Parameters: Audio file path and movement speed (kArg2 ignored)
  kk OSClisten gi_osc_handle, "/play/gangene", "iisff", kBusID, kChID, Sfile, kArg1, kArg2
  if (kk == 1 && kBusID < giBuses && kChID < giChannels) then
		String sprintfk "i \"Gangene\" 0 1 %d %d \"%s\" %f", kBusID, kChID, Sfile, kArg1
    printks("%s\n", 1, String)
		scoreline String, 1
    kgoto next
  endif

  ; Distribution rooms. Parameters: Audio file path, movement speed and room (2 or 3)
  kk OSClisten gi_osc_handle, "/play/rommene", "iisff", kBusID, kChID, Sfile, kArg1, kArg2
  if (kk == 1 && kBusID < giBuses && kChID < giChannels) then
    kRoom = int(kArg1)
		String sprintfk "i \"Rommene\" 0 1 %d %d \"%s\" %f %d", kBusID, kChID, Sfile, kArg1, kRoom
    printks("%s\n", 1, String)
		scoreline String, 1
    kgoto next
  endif

  ; Distribution café area. Parameters: Audio file path and movement speed (kArg2 ignored)
  kk OSClisten gi_osc_handle, "/play/kafe", "iisff", kBusID, kChID, Sfile, kArg1, kArg2
  if (kk == 1 && kBusID < giBuses && kChID < giChannels) then
		String sprintfk "i \"Kafe\" 0 1 %d %d \"%s\" %f", kBusID, kChID, Sfile, kArg1
    printks("%s\n", 1, String)
		scoreline String, 1
    kgoto next
  endif
  
  ; Distribution wall. Parameters: Audio file path and movement speed (kArg2 ignored)
  kk OSClisten gi_osc_handle, "/play/veggen", "iisff", kBusID, kChID, Sfile, kArg1, kArg2
  if (kk == 1 && kBusID < giBuses && kChID < giChannels) then
		String sprintfk "i \"Veggen\" 0 1 %d %d \"%s\" %f", kBusID, kChID, Sfile, kArg1
    printks("%s\n", 1, String)
		scoreline String, 1
    kgoto next
  endif
  
  ; Volume adjustments on channels
  kk OSClisten gi_osc_handle, "/channel/fadein", "iif", kBusID, kChID, kArg1
  if (kk == 1 && kChID < giChannels) then
    event "i", 20, 0, kArg1, kChID, 1.0
    kgoto next
  endif

  kk OSClisten gi_osc_handle, "/channel/fadeout", "iif", kBusID, kChID, kArg1
  if (kk == 1 && kChID < giChannels) then
    event "i", 20, 0, kArg1, kChID, 0.0
    kgoto next
  endif

  kk OSClisten gi_osc_handle, "/channel/vol/abs", "iiff", kBusID, kChID, kArg1, kArg2
  if (kk == 1 && kChID < giChannels) then
    event "i", 30, 0, kArg2, kChID, kArg1
    kgoto next
  endif

  kk OSClisten gi_osc_handle, "/channel/vol/rel", "iiff", kBusID, kChID, kArg1, kArg2
  if (kk == 1 && kChID < giChannels) then
    event "i", 35, 0, kArg2, kChID, kArg1
    kgoto next
  endif

  ; Volume adjustments on buses (correponds to audio streams)
  kk OSClisten gi_osc_handle, "/bus/fadein", "iif", kBusID, kChID, kArg1
  if (kk == 1 && kBusID < giBuses) then
		String sprintfk "i Fade in bus %d, duration  %f", kBusID, kArg1
    printks("%s\n", 1, String)
    event "i", 40, 0, kArg1, kBusID, 1.0
    kgoto next
  endif

  kk OSClisten gi_osc_handle, "/bus/fadeout", "iif", kBusID, kChID, kArg1
  if (kk == 1 && kBusID < giBuses) then
		String sprintfk "i Fade out bus %d, duration  %f", kBusID, kArg1
    printks("%s\n", 1, String)
    event "i", 40, 0, kArg1, kBusID, 0.0
    kgoto next
  endif

  kk OSClisten gi_osc_handle, "/bus/vol/abs", "iiff", kBusID, kChID, kArg1, kArg2
  if (kk == 1 && kBusID < giBuses) then
    event "i", 50, 0, kArg2, kBusID, kArg1
    kgoto next
  endif

  kk OSClisten gi_osc_handle, "/bus/vol/rel", "iiff", kBusID, kChID, kArg1, kArg2
  if (kk == 1 && kBusID < giBuses) then
    event "i", 55, 0, kArg2, kBusID, kArg1
    kgoto next
  endif

  kk OSClisten gi_osc_handle, "/stop", "ii", kBusID, kChID
  if (kk == 1 && kChID < giChannels) then
    gkChStop[kChID] = 1
    kgoto next
  endif

end:

endin

instr 10 ;init
		kndx init 0
		kbusndx init 0
		until kndx == giChannels do
					gkChVol[kndx] = 1
					gkChFade[kndx] = 0.3
					gkChStop[kndx] = 0
					kndx = kndx+1
		od
		until kbusndx == giBuses do
					gkBusVol[kbusndx] = 1
					gkBusFade[kbusndx] = 1
					kbusndx = kbusndx+1
		od
		turnoff
endin

instr 20 ; fade buffer
	  kStart = gkChFade[p4]
    gkChFade[p4] linseg i(kStart), p3, p5
endin

instr 30 ; volume buffer (abs)
	  kStart = gkChVol[p4]
    gkChVol[p4] linseg i(kStart), p3, p5
endin

instr 35 ; volume buffer (rel)
	  kStart = gkChVol[p4]
		iend = i(kStart) + p5
    gkChVol[p4] linseg i(kStart), p3, iend
endin

instr 40 ; fade master
	  kStart = gkBusFade[p4]
    gkBusFade[p4] linseg i(kStart), p3, p5
endin

instr 50 ; volume master (abs)
	  kStart = gkBusVol[p4]
    gkBusVol[p4] linseg i(kStart), p3, p5
endin

instr 55 ; volume master (rel)
	  kStart = gkBusVol[p4]
	  iend = i(kStart) + p5
    gkBusVol[p4] linseg i(kStart), p3, iend
endin

#include "basslaget.inc"
#include "veggen.inc"
#include "gangene.inc"
#include "rommene.inc"
#include "kafe.inc"

instr Outputfilters	
  
    ; Pre-filtering the ceiling loudspeakers
		iDNH = 90	; HPF 
		
		a1 chnget "gang_1"
		a1 atone a1, iDNH
		outch 1, a1
		chnclear "gang_1"
		
		a2	 chnget "gang_2"
		a2 atone a2, iDNH
		outch 2, a2
		chnclear "gang_2"
		
		a3	 chnget "gang_3"
		a3 atone a3, iDNH
		outch 3, a3
		chnclear "gang_3"
		
		a4	 chnget "gang_4"
		a4 atone a4, iDNH
		outch 4, a4
		chnclear "gang_4"
		
		a5	 chnget "gang_5"
		a5 atone a5, iDNH
		outch 5, a5
		chnclear "gang_5"
		
		a6	 chnget "gang_6"
		a6 atone a6, iDNH
		outch 6, a6
		chnclear "gang_6"
		
		a7	 chnget "gang_7"
		a7 atone a7, iDNH
		outch 7, a7
		chnclear "gang_7"
		
		a8	 chnget "gang_8"
		a8 atone a8, iDNH
		outch 8, a8
		chnclear "gang_8"

    ; No filtering on the active loudspeakers in the glass rooms		
		a9	 chnget "rom1_1"
		outch 9, a9
		chnclear "rom1_1"
		
		a10	chnget "rom1_2"
		outch 10, a10
		chnclear "rom1_2"
		
		a11	chnget "rom1_3"
		outch 11, a11
		chnclear "rom1_3"
		
		a12	chnget "rom1_4"
		outch 12, a12
		chnclear "rom1_4"

		a13	chnget "rom2_1"
		outch 13, a13
		chnclear "rom2_1"

		a14	chnget "rom2_2"
		outch 14, a14
		chnclear "rom2_2"

		a15	chnget "rom2_3"
		outch 15, a15
		chnclear "rom2_3"

		a16	chnget "rom2_4"
		outch 16, a16
		chnclear "rom2_4"

		a17	chnget "rom3_1"
		outch 17, a17
		chnclear "rom3_1"

		a18	chnget "rom3_2"
		outch 18, a18
		chnclear "rom3_2"

		a19	chnget "rom3_3"
		outch 19, a19
		chnclear "rom3_3"

		a20	chnget "vegg_1"
		outch 20, a20
		chnclear "vegg_1"
		
		a21	chnget "vegg_2"
		outch 21, a21
		chnclear "vegg_2"

		a22	chnget "vegg_3"
		outch 22, a22
		chnclear "vegg_3"

		a23	chnget "vegg_4"
		outch 23, a23
		chnclear "vegg_4"

		a24	chnget "vegg_5"
		outch 24, a24
		chnclear "vegg_5"
		
endin

</CsInstruments>

<CsScore>
i 10 0 1
f 0 z ; run "forever"
e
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
