#ifndef LOGIN_H
#define LOGIN_H


#include <stdbool.h>


#define MAX_LOGIN_LEN 64

// One login account = one node of the linked list
typedef struct Credentials {
    char username[MAX_LOGIN_LEN];
    char password[MAX_LOGIN_LEN];
    struct Credentials *next;
} Credentials;

// The 2 list heads
extern Credentials *worker_logins;
extern Credentials *client_logins;

// These funcs read “username;password” lines from the file into the list
void load_worker_logins(Credentials **head, const char *path);
void load_user_logins(Credentials **head, const char *path);

// Writes all the login “username;password” in the files then frees the list and assigne the head NULL
void save_worker_logins(Credentials **head, const char *path);
void save_user_logins(Credentials **head, const char *path);


// Login check: True only if both username and password are correct!
bool check_worker_login(const Credentials *creds);
bool check_client_login(const Credentials *creds);

// Register will add a  new account to the list of logins
bool register_worker(const Credentials *creds);
bool register_client(const Credentials *creds);

#endif
