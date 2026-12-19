/* 
* C code to set the environment variables 
*
*   TERMINFO 
*   TERM
*   HOME 
*   SSL_CERT_FILE
*
* if they are not already set
*
*/

#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <unistd.h>
#include <pwd.h>
#include <sys/stat.h>


static int dir_exists(const char *path) {
    struct stat st;
    return (stat(path, &st) == 0 && S_ISDIR(st.st_mode));
}


static int file_exists(const char *path) {
    struct stat st;
    return (stat(path, &st) == 0 && S_ISREG(st.st_mode));
}

static int setup_terminfo(void) {
    /* do nothing if TERMINFO is already set */
    if (getenv("TERMINFO") != NULL)
        return 0;

    static const char *candidates[] = {
        "/data/local/tmp/usr/share/terminfo",
        "/data/local/tmp/sysroot/etc/terminfo",
        "/system/etc/terminfo",
        "/system_ext/etc/terminfo",
        "/product/etc/terminfo",
        NULL
    };

    for (int i = 0; candidates[i] != NULL; i++) {
        if (dir_exists(candidates[i])) {
            setenv("TERMINFO", candidates[i], 0);
            return 0;
        }
    }
    return 1 ;
}

static void setup_term(void) {
    /* do nothing if TERM is already set */
    if (getenv("TERM") != NULL)
        return;

    setenv("TERM", "xterm-256color", 0);
            return;
}

static void setup_home(void) {
    const char *home = getenv("HOME");

    /* do nothing if HOME is already set to any value other then "/" */
    if (home != NULL && home[0] != '\0' && strcmp(home, "/") != 0)
        return;

    const char *username = NULL;
    struct passwd *pw = getpwuid(getuid());
    if (pw != NULL && pw->pw_name != NULL && pw->pw_name[0] != '\0')
        username = pw->pw_name;

    if (username != NULL) {
        char candidate[256];
        snprintf(candidate, sizeof(candidate),
                 "/data/local/tmp/sysroot/home/%s", username);

        if (dir_exists(candidate)) {
            setenv("HOME", candidate, 1);
            return;
        }
    }

    /* Fallback: no user name defined or the home directory for the user does not exist */
    setenv("HOME", "/data/local/tmp", 1);
}

static void setup_ssl_cert_file(void) {
    /* do nothing if SSL_CERT_FILE is already set */
    if (getenv("SSL_CERT_FILE") != NULL)
        return;

    static const char *candidates[] = {
        "./ca-certificates.crt",
        "/etc/security/ca-certificates.crt",
        "/data/local/tmp/sysroot/etc/security/ca-certificates.crt",
        NULL
    };

    for (int i = 0; candidates[i] != NULL; i++) {
        if (file_exists(candidates[i])) {
            setenv("SSL_CERT_FILE", candidates[i], 0);
            return;
        }
    }
    /* no file found -> SSL_CERT_FILE is not set */
}


/* 
* print the values of the environment variables if the variable VERBOSE is set
*/

static void dump_env_if_verbose(void) {
    const char *verbose = getenv("VERBOSE");
    if (verbose == NULL || verbose[0] == '\0')
        return;

    const char *home = getenv("HOME");
    const char *terminfo = getenv("TERMINFO");
    const char *term = getenv("TERM");
    const char *ssl_cert_file = getenv("SSL_CERT_FILE");

    fprintf(stderr, "HOME=%s\n",     home     ? home     : "(unset)");
    fprintf(stderr, "TERM=%s\n",     term     ? term     : "(unset)");
    fprintf(stderr, "TERMINFO=%s\n", terminfo ? terminfo : "(unset)");
    fprintf(stderr, "SSL_CERT_FILE=%s\n", ssl_cert_file ? ssl_cert_file : "(unset)");
    
}

/*
# use this code to print the value of variable to STDERR (for debugging only)
*/
/*

    fprintf(stderr, "DEBUG: candidate is %s, \n", candidate );
*/
    
 add this code in the function main to set the missing environment variables

/*

    setup_home();

    setup_ssl_cert_file();

    setup_term() ;
    
    int terminfo_status;
    terminfo_status = setup_terminfo();

    if (terminfo_status != 0) {
        fprintf(stderr,
            "Error: TERMINFO is not set and no terminfo database was found.\n"
            "Searched in:\n"
            "  /data/local/tmp/usr/share/terminfo\n"
            "  /data/local/tmp/sysroot/etc/terminfo\n"
            "  /system/etc/terminfo\n"
            "  /system_ext/etc/terminfo\n"
            "  /product/etc/terminfo\n"
            "Please set TERMINFO to a valid terminfo directory "
            "or install the database.\n");
        return 1;
    }

    dump_env_if_verbose();

*/
