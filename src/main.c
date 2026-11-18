#include <stdio.h>    
#include "resevation.h"
#include "departure.h"
#include "list.h"
#include "station.h"
#include "menu.h"


int main(){

  show_project_info();

   //because why not

  char user_status[20];

  user_status = determine_user();//to find out if its a worker or a client
  load_files(user_status);
  login(user_status);


  do{
    show_menu(user_status);
    choice = take_user_choice(user_status);
    do_the_task(user_status,choice);
  



}while(choice != "QUIT" );  //quit is 0 for both





}
reservation.c:
//save reservation
