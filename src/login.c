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

    /* Find the last node (in case the list is not empty) */
    Credentials *tail = *head;
    while (tail != NULL && tail->next != NULL) {
        tail = tail->next;
    }

    char line[256];
    while (fgets(line, sizeof(line), file) != NULL) {
        char user[MAX_LOGIN_LEN];
        char pass[MAX_LOGIN_LEN];

        /* Skip blank or broken lines. \r handles files saved on Windows. */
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
            *head = node;          /* list was empty */
        } else {
            tail->next = node;     /* attach at the end */
        }
        tail = node;
    }

    fclose(file);
}

/* Writes every node as “username;password”, frees each node,
   and sets the head to NULL. */
static void save_login_file(Credentials **head, const char *path)
{
    if (head == NULL || path == NULL) {
        return;
    }

    FILE *file = fopen(path, “w”);
    if (file == NULL) {
        perror(“Could not open login file for writing”);
        /* still free the list below so we don’t leak memory */
    }

    Credentials *cur = *head;
    while (cur != NULL) {
        Credentials *next = cur->next;   /* save it before free() */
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


/* -——— Public functions -——— */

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
