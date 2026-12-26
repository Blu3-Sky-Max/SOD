#ifndef  SOD_BASS__H 


#define SOD_BASS__H 

#include "blu3.h" 

#include <pipewire/impl-module.h>




#ifdef SOD_B_ARGS

static const char * sod_bass_args =  "{"

"node.description =\"SOD Bass\" "
"media.name = \"SOD Bass Enable\" "

"filter.graph = {"  

"nodes  = [ "
"{ "
" type = builtin "
"name = bass "			
"label = bq_lowshelf "
	"control = { \"Freq\" = 250.0 \"Q\" = 0.7 \"Gain\" = 80.0 }"  /* low shelf: boosts below Freq (Hz) by Gain (dB); Q shapes the slope */ 
		       	 
		"} "
		"]" 
"}   "

 " audio.channels = 2 "

 " audio.position= [ FL FR ] "
  
 " capture.props = { "
	 " node.name= \"effect_input.sod_bass\" "  
	"	  media.class= Audio/Sink  " 
 " filter.smart = true "        /* smart filter: WirePlumber inserts it before the default sink */ 
"   filter.smart.name = \"SOD_Bass\" "  
"} " 

" playback.props = { " 
   " 	 node.name= \"effect_output.sod_bass\" "  
	 
		" node.passive= true " 
" } "
"}" ; 

#endif 






int  sod_load_up_bass( sod_info * );

void sod_bass_signal_handler ( void * d, int sig_n); 

#endif  /* end of sod  bass */  
