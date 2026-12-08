#include <stdio.h>
#include <stdlib.h>
#include <dirent.h>
#include <unistd.h>

int main() {
    struct dirent **namelist;
    int n, i;
    char pathname[100];

    if (getcwd(pathname, sizeof(pathname)) == NULL) {
        perror("getcwd");
        return 1;
    }

    n = scandir(pathname, &namelist, NULL, alphasort);
    if (n < 0) {
        printf("Error\n");
    } else {
        for (i = 0; i < n; i++) {
            if (namelist[i]->d_name[0] != '.')
                printf("%-20s", namelist[i]->d_name);
            free(namelist[i]);
        }
        free(namelist);
        printf("\n");
    }

    return 0;
}
