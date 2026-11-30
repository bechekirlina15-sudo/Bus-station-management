#ifndef FEEDBACK_H
#define FEEDBACK_H

#define FEEDBACK_MAX 200

// Feedback is NOT kept in a linked list: each message is appended straight to the file.
// File format, one feedback per line:  username;message
// (a username can't contain ';', so everything after the FIRST ';' is the message)

// Client option 6: read a message and append "current_username;message" to FILE_FEEDBACK
void add_feed_back(void);

// Optional worker option: print every feedback stored in FILE_FEEDBACK
void show_feedback(void);

#endif
 