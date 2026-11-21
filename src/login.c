#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include “login.h”

// Creating empty lists at the start
Credentials *worker_logins = NULL;
Credentials *client_logins = NULL;




// this function reeds from a file every "usernamr;password" line and the appends it to the end of the list
// Appending at the end of the list will keep the same order in the files
static void load_login_file(Credentials **head, const char *path)
{
    if (head == NULL || path == NULL) {
        return;
    }

    FILE *file = fopen(path, “r”);
    if (file == NULL) {
        return;   // exit in case empty file
    }

    // Find the last node
    Credentials *tail = *head;
    while (tail != NULL && tail->next != NULL) {
        tail = tail->next;
    }

    char line[256];
    while (fgets(line, sizeof(line), file) != NULL) {
        char user[MAX_LOGIN_LEN];
        char pass[MAX_LOGIN_LEN];

        // Handels only line that folow the format "username;password"
        if (sscanf(line, “%63[^;\r\n];%63[^;\r\n]”, user, pass) != 2) {
            continue;
        }

        Credentials *node = malloc(sizeof(Credentials));
        if (node == NULL) {
            perror(“Failed to allocate login node”);
            break;
        }
        strcpy(node->username, user);
        strcpy(node->password, pass);
        node->next = NULL;

        if (tail == NULL) {
            *head = node;          // list was empty
        } else {
            tail->next = node;
        }
        tail = node;
    }

    fclose(file);
}

// func writes every node as “username;password”, frees each node and sets the head to NULL
static void save_login_file(Credentials **head, const char *path)
{
    if (head == NULL || path == NULL) {
        return;
    }

    FILE *file = fopen(path, “w”);
    if (file == NULL) {
        perror(“Could not open login file for writing”);

    }

    Credentials *cur = *head;
    while (cur != NULL) {
        Credentials *next = cur->next;
        if (file != NULL) {
            fprintf(file, “%s;%s\n”, cur->username, cur->password);
        }
        free(cur);
        cur = next;
    }

    if (file != NULL) {
        fclose(file);
    }
    *head = NULL;
}


// Calling the funcs

void load_worker_logins(Credentials **head, const char *path)
{
    load_login_file(head, path);
}

void load_user_logins(Credentials **head, const char *path)
{
    load_login_file(head, path);
}

void save_worker_logins(Credentials **head, const char *path)
{
    save_login_file(head, path);
}

void save_user_logins(Credentials **head, const char *path)
{
    save_login_file(head, path);
}




// Creating the login & signe-up funcs :)

//Returns a ptr to  the node with this username, or NULL if username not found
static Credentials *find_login(Credentials *head, const char *username)
{
    for (Credentials *cur = head; cur != NULL; cur = cur->next) {
        if (strcmp(cur->username, username) == 0) {
            return cur;
        }
    }
    return NULL;
}

//True only if the username exists and the password matches
static bool check_login(Credentials *head, const Credentials *creds)
{
    if (creds == NULL) {
        return false;
    }

    Credentials *account = find_login(head, creds->username);
    if (account == NULL) {
        return false;                      /* unknown username */
    }
    return strcmp(account->password, creds->password) == 0;
}


/* REALLY IMPORTANT: the ; is a spacial char, it's the seperator of the two fileds username and password
                    in files it will be stored as "username;password" you can't have a usrname or passwrd containig ;
                    cuz it will raise errors
                    eg: username: abc;b
                        psswrd: ajahs

                    the program will crach at ; !*/


static bool is_valid_field(const char *text)
{
    if (text == NULL || text[0] == ‘\0’) {
        return false;
    }
    if (strchr(text, ‘;’) != NULL) {
        return false;
    }
    return true;
}

/* Adds a copy of creds at the end of the list.
   The file is updated later, when save_..._logins() runs at quit. */
static bool register_login(Credentials **head, const Credentials *creds)
{
    if (head == NULL || creds == NULL) {
        return false;
    }
    if (!is_valid_field(creds->username) || !is_valid_field(creds->password)) {
        return false;
    }
    if (find_login(*head, creds->username) != NULL) {
        return false;                      /* username already taken */
    }

    Credentials *node = malloc(sizeof(Credentials));
    if (node == NULL) {
        perror(“Failed to allocate login node”);
        return false;
    }
    strncpy(node->username, creds->username, MAX_LOGIN_LEN - 1);
    node->username[MAX_LOGIN_LEN - 1] = ‘\0’;
    strncpy(node->password, creds->password, MAX_LOGIN_LEN - 1);
    node->password[MAX_LOGIN_LEN - 1] = ‘\0’;
    node->next = NULL;

    if (*head == NULL) {
        *head = node;                      /* first account */
        return true;
    }

    Credentials *tail = *head;
    while (tail->next != NULL) {
        tail = tail->next;
    }
    tail->next = node;
    return true;
}


/* -——— Public functions (called from helper.c) -——— */

bool check_worker_login(const Credentials *creds)
{
    return check_login(worker_logins, creds);
}

bool check_client_login(const Credentials *creds)
{
    return check_login(client_logins, creds);
}

bool register_worker(const Credentials *creds)
{
    return register_login(&worker_logins, creds);
}

bool register_client(const Credentials *creds)
{
    return register_login(&client_logins, creds);
}
