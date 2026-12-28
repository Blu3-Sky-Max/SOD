#include "blu3.h" 
#include "bass.h" 
#include "sink.h"
#include "log.h" 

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


  /*  get process id */ 


int sod_pid_(void) {

	__pid_t sod_pid; 

       const char *get_user_env; char sod_runtime[512];  

	sod_pid = getpid () ;   /* get the process id */ 
        
         get_user_env = getenv ("XDG_RUNTIME_DIR"); 	 /*get user runtime envirnoment */ 

	 if ( get_user_env == NULL) {  
		 sod_error("Failed to create runtime DIR\n" ) ; 
	    return FAIL_CREATING_ENV ; 
	 } 
          
	 int size_n =  snprintf(sod_runtime, sizeof(sod_runtime), "%s/sod.pid", get_user_env);  /* join the user runtime freedestop with string sod.pid
												   store it in sod_runtime
												   */ 

	  if ( size_n <= 0 || size_n >= sizeof(sod_runtime) ){ 

		  sod_error ("Runtime time file failedi\n" ); 

			  return FAIL_CREATING_ENV; 
	  } 


	 __sod_pid = fopen (sod_runtime, "w"); 

	 if (  _Sod_File_Checker (__sod_pid) ){ 

		sod_error ("Failed to open user path" ); 

		 return FAIL_FILE_A ;
	 }  

          fprintf(__sod_pid, "%d\n", sod_pid); 

	  /* do like to change the permission on the file */ 

	  
	  if ( _sod_file_chmod_rw_r(sod_runtime) ){

		 sod_error("CHMOD FAILED\n " );  
		  return FAIL_CHMOD; 
	  } 



	fclose (__sod_pid); 


	return 0; 

} 


