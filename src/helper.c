

char worker_menu[100]="0-quite\n
...";
char client_menu[100]="0-quite\n
...";

Departure *current_departure = NULL;
Departure *past_departure = NULL;
Bus *buses = NULL;
Destination *destinations = NULL;
Login 


show_project_info(){}

bool login(){
  username_valid = false;
  password_valid = false:
  
  
  do
  scanf()
  
  if(){
  username_valid = true;
  }


  
  }while(! user_name_valid || ! password_valid )
  return true;
  }


void show_menu(user_status){
      if(user_status=="worker"){
        printf(worker_menu);
      
      }
      else{
      printf(
      client_menu);
      
      
      
      }
    
  }

int take_user_choice()
  
  //show menu for each client or worker
   
    
   
    
    
      if(user_status==worker){
    
      int choice = 
      switch (choice)
        {
            case 0;          save_and_quit();           break;
            case 1;          add_departure(&head);      break;
            case 1;          add_departure(&head);      break;
            case 2;          delete_departure(&head);   break;
            case 3;          modify_time(head);         break;
            case 4;          search_destination(head);  break; //add the func add bus, add destination
            case 5;          display_all(head);         break;
            case 6;          display_by_time(&head);    break;
            case 7;          display_statistics(head);  break;
            case 8;                                     break;
        }
      
      
      
      
      }
      else{
            case 0;          save_and_quit();           break;
            case 1;          reserve_seat(head);        break;
            case 4;          display_reservation(head);         break;
            case 2;          search_departure(head).    break;
            case 3;          cancel_reservation(head);  break;    //real money
            case 4;          display_all(head);         break;
            case 5;          display_by_time(&head);    break;
            case 6;          add_feed_back();           break;
        }
          
      }
 
  
  }
// ALL FILES
//1

  void load_files(user_status){
  {
    if(user_status="worker"){
    
      load_current_departures();
      load_past_departures();
      load_buses(); //to create a departure, you need to look through the existing buses and destinations
      load_destination();
      load_worker_logins()
    }
  else{
    
    load_reservation();
    save_current_departures();
    save_past_departures();
    save_buses(); //to create a departure, you need to look through the existing buses and destinations
    save_destination();
    save_use_logins();
    }
    
  }
  
  void save_and_quit()
  {
  save_reservation();
  save_current_departures(user_status);
  save_past_departures();
  save_buses(); //to create a departure, you need to look through the existing buses and destinations
  save_destination();
  save_woker_logins();
  save_user_logins();
    
  }
  
  //make a logginuser.c (as a struct)
 
  
  =======================
  à     à      à      à =  
  1     2      3      4 =
  t     t      f      t =
  =======================
  
// empty exemples about save and load a file


int save_file(const char *filepath, const void *data, size_t size) {
    FILE *file = fopen(filepath, "wb");
    if (file == NULL) {
        perror("Error opening file for writing");
        return -1;
    }



    fclose(file);
    return 0;
}


int load_file(const char *filepath, void *buffer, size_t size) {
    FILE *file = fopen(filepath, "rb");
    if (file == NULL) {
        perror("Error opening file for reading");
        return -1;
    }


    fclose(file);
    return 0;
}
  
  int save_buses(const char *path //simply path ,)
{
    
    
    
    }
  
  
