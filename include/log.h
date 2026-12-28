

#ifndef __SOD_LOG__ 

#define __SOD_LOG__ 
 
#include "blu3.h"
#include <sys/stat.h>

FILE * __sod_log_p, * __sod_pid, * __sod_remover; 




static inline int _Sod_File_Checker ( FILE * __sod)
{  
if ( ( ! __sod)) 

      return FAIL_FILE_A ; 


 return 0;


} 

static inline int  _sod_file_chmod_all_rwx ( const char * _sod) 
{ 
	if ( ( chmod(_sod, 0777) ) !=0 ) /* chmode return 0 on success */  
		
		return FAIL_CHMOD; 

	return 0; 
}

static inline int _sod_file_chmod_rw_r ( const char * _sod) 
{ 
	if ( ( chmod(_sod, 0640) ) !=0 )  /* pipewire use same mode for their runtime */ 

		return FAIL_CHMOD; 

	return 0; 

} 







#endif 
