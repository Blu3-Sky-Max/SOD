#ifndef  SOD_BASS__H 


#define SOD_BASS__H 


#include <pipewire/impl-module.h>






static const char * sod_bass_args =  "{"

"node.description =\"SOD Bass\" "
"media.name = \"SOD Bass Enable\" "

"filter.graph = {"  

"nodes  = [ "
"{ "
" type = builtin "
"name = bass "			
"label = bq_lowshelf "
	"control = { \"Freq\" = 120.0 \"Q\" = 0.7 \"Gain\" = 6.0 }"
		       	 
		"} "
		"]" 
"}   "

 " audio.channels = 2 "

 " audio.position= [ FL FR ] "
  
 " capture.props = { "
	 " node.name= \"effect_input.sod_bass\" "  
	"	  media.class= Audio/Sink  " 
 " } " 

" playback.props = { " 
   " 	 node.name= \"effect_output.sod_bass\" "  
	 
		" node.passive= true " 
" } "
"}" ; 











#endif  /* end of sod  bass */  
