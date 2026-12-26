#include "blu3.h" 
#include "bass.h" 
#include "sink.h"

/* [signal  quit] */  
void sod_signal( void * data, int signal_num) {
 
	struct  pw_main_loop *main_loop = data;
	
	pw_main_loop_quit(main_loop);

	SOD_PUT; 

}
 

 /* [sig bass] */ 
void sod_bass_signal_handler ( void * d, int sig_n) { 
       
	sod_info *S_data = d; 

	if ( sig_n ==  SIGUSR1 && S_data -> bass_status == FALSE){  
		sod_load_up_bass (S_data);
		 

		S_data -> bass_status = TRUE; 

	} 

       if ( sig_n == SIGUSR2  && S_data -> bass_status  == TRUE) { 
    
           sod_release_bass ( S_data ); 

	   S_data -> bass_status = FALSE; 

 } 	   
  



} 


