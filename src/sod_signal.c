#include "blu3.h" 
#include "bass.h" 
#include "sink.h"
#include "log.h" 


/* [ remove sod.pid file  ] */ 

static int  sod_remove_pid ( void ) 
{ 
	  const char * get_user_env;  char sod_runtime [512];

        get_user_env = getenv ("XDG_RUNTIME_DIR"); /* you can't know forsure the user account will be 1000 let shell get it */


        if ( get_user_env == NULL) {
                 sod_error("Failed to locate user runtime DIR\n" ) ;
            return FAIL_CREATING_ENV ;
         }

         int size_n =  snprintf(sod_runtime, sizeof(sod_runtime), "%s/sod.pid", get_user_env);  /* join the user runtime freedestop with string sod.pid
                                                                                                   store it in sod_runtime
                                                                                                   */

          if ( size_n <= 0 || size_n >= sizeof(sod_runtime) ){

                  sod_error ("Runtime time file failed to created\n" );

                          return FAIL_CREATING_ENV;
          }




	  if ( remove (sod_runtime) == -1 ) {
		  
		  sod_error ("Failed to remove %s\n",sod_runtime);

		 return -1; 

	  }  


	  return 0; 

} 




                




/* [signal  quit] */  
void sod_signal( void * data, int signal_num) {
 
	struct  pw_main_loop *main_loop = data;

	sod_remove_pid ( );
       
 	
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
		 sod_error("Failed to locate user runtime DIR\n" ) ; 
	    return FAIL_CREATING_ENV ; 
	 } 
          
	 int size_n =  snprintf(sod_runtime, sizeof(sod_runtime), "%s/sod.pid", get_user_env);  /* join the user runtime freedestop with string sod.pid
												   store it in sod_runtime
												   */ 

	  if ( size_n <= 0 || size_n >= sizeof(sod_runtime) ){ 

		  sod_error ("Runtime time file failed to creae\n" ); 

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

int sod_bass_controller (const char **argv ) {
	
	const char * get_user_env;  char sod_runtime [512]; 
	
	get_user_env = getenv ("XDG_RUNTIME_DIR"); /* you can't know forsure the user account will be 1000 let machine get it */
	
	
	if ( get_user_env == NULL) {
                 sod_error("Failed to locate user runtime DIR\n" ) ;
            return FAIL_CREATING_ENV ;
         }

         int size_n =  snprintf(sod_runtime, sizeof(sod_runtime), "%s/sod.pid", get_user_env);  /* join the user runtime freedestop with string sod.pid
                                                                                                   store it in sod_runtime
                                                                                                   */

          if ( size_n <= 0 || size_n >= sizeof(sod_runtime) ){

                  sod_error ("Runtime time file failed to created\n" );

                          return FAIL_CREATING_ENV;
          }



     __sod_log_p = fopen (sod_runtime,"r"); 

     if (  _Sod_File_Checker (__sod_log_p) ){

                sod_error ("SOD is not running\n" );

                 return FAIL_FILE_A ;
         }
      
     int _sod_pid_check, f_check; 


    f_check =  fscanf(__sod_log_p, "%d",& _sod_pid_check);

    fclose (__sod_log_p);  /* done using stream */  

      if ( _sod_pid_check <= 1 && f_check <= 1 ) 

	      return FAIL_FILE_A; 

     if (  strcmp(argv[2], "on" ) == 0 ) {

	    if ( kill (_sod_pid_check, SIGUSR1) == -1 ){ /* check man 2 kill */  

		    sod_print("Bass On Failed\n"); 

		    return FAIL_KILL; 
		     } 

	    return BASS_ON; 
     } 

      if (  strcmp(argv[2], "off" ) == 0 ) {

            if ( kill (_sod_pid_check, SIGUSR2) == -1  ){

                    sod_print("Bass Off Failed\n");

                    return FAIL_KILL;
                     }

            return BASS_OFF;
     }


          


  return BASS_NONE; 

} 

