#define SOD_B_ARGS

#include "bass.h" 


   /* bass module destroyed: remove its listener and clear the pointer */  
static void sod_destory_bass (void * user_data) { 

	sod_info *bass_data = user_data; 
   

	  spa_hook_remove(&bass_data -> sod_bass_registry);

	  bass_data -> sod_bass = NULL; 

}  

  
   
    /* [Sod bass event callback ] */ 

static const struct pw_impl_module_events  sod_bass_event = { 

	PW_VERSION_IMPL_MODULE_EVENTS, 

	.destroy=sod_destory_bass, 


};  





 /* [load the bass filter if not already loaded (caller uses it for Night] */ 

int  sod_load_up_bass( sod_info * bass) { 

	if (  bass -> sod_context  && ! (bass -> sod_bass) ) {
		
		bass -> sod_bass=pw_context_load_module ( bass -> sod_context, "libpipewire-module-filter-chain" ,sod_bass_args,  NULL ) ;
		
		if ( ! bass ->  sod_bass){
			
			sod_error ("Bass filter failed to load modules \n");
			
			return ALLOC_FAIL;
		
		}


	

		 pw_impl_module_add_listener( bass -> sod_bass, &bass -> sod_bass_registry, &sod_bass_event, bass); 

	 
	}
        return 0; 	


} 
  /*[release  bass if not night_vol and node sod_bass loaded] */ 
void sod_release_bass(sod_info *b_r) { 
   

	 if ( b_r -> sod_bass) {

	        b_r -> bass_status = FALSE; 

		 pw_impl_module_destroy( b_r -> sod_bass);

	 }  


} 

