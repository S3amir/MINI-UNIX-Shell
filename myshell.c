#include <stdio.h> 
#include <stdlib.h> 
#include <string.h> 
#include <unistd.h> 
#include <sys/wait.h> 
 
int main(void) { 
    char line[1024]; 
    char *words[64]; 
    while (printf("(O_O )> "), fgets(line, sizeof line, stdin)) { 
        int n = 0; 
        char *w = strtok(line, " \t\n"); 
        while (w != NULL && n < 63) { 
            words[n++] = w; 
            w = strtok(NULL, " \t\n"); 
        } 
        if (n == 0) continue; 
        words[n] = NULL; 
        if (strcmp(words[0], "exit") == 0) break; 
 
        if (strcmp(words[0], "cd") == 0) { 
            const char *dir = words[1] ? words[1] : getenv("HOME"); 
            if (dir == NULL || chdir(dir) != 0) perror("cd"); 
            continue; 
        } 
 
        if (strcmp(words[0], "pwd") == 0) { 
            char cwd[1024]; 
            if (getcwd(cwd, sizeof cwd)) printf("%s\n", cwd); 
            continue; 
        } 
        if (strcmp(words[0], "cosmic") == 0) { 
            printf("Group: COSMIC\n"); 
            printf("Members: Rababe, Amir, Doha\n"); 
            continue; 
        } 
        if (strcmp(words[0], "help") == 0) { 
            printf("\n=== MINI-UNIX SHELL: available commands ===\n\n"); 
            printf("Built-in commands:\n"); 
            printf("  cd <folder>   change the current folder (cd alone goes home)\n"); 
            printf("  pwd           show the current folder\n"); 
            printf("  cosmic        show our group name and members\n"); 
            printf("  help          show this list\n"); 
            printf("  exit          quit the shell (or press Ctrl+D)\n\n"); 
            printf("  ls, ls -l     list files\n"); 
            printf("  cat <file>    show a file's content\n"); 
            printf("  echo <text>   print text\n"); 
            printf("  date          show date and time\n"); 
            printf("  mkdir <name>  create a folder\n"); 
            printf("  clear         clear the screen\n\n"); 
            continue; 
        } 
        pid_t pid = fork(); 
        if (pid == 0) { 
            execvp(words[0], words); 
            perror(words[0]); 
            _exit(127); 
        } 
        if (pid < 0) perror("fork"); 
        else waitpid(pid, NULL, 0); 
} 
printf("\n"); 
return 0; 

