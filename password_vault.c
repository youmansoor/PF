#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

struct Account
{
    char website[20];
    char username[20];
    char password[20];
};

struct Account list[50];
char master[20];
int total = 0;

/* XOR: call once to lock, call again to unlock */
void lock(char text[])
{
    int i;
    for (i = 0; text[i] != '\0'; i++)
    {
        text[i] = text[i] ^ 5;
    }
}

/* write everything into the file */
void save()
{
    FILE *fp = fopen("vault.dat", "wb");
    fwrite(master, sizeof(master), 1, fp);
    fwrite(&total, sizeof(total), 1, fp);
    fwrite(list, sizeof(list), 1, fp);
    fclose(fp);
}

/* read everything from the file */
void load()
{
    FILE *fp = fopen("vault.dat", "rb");

    if (fp == NULL)     /* first time: no file yet */
    {
        printf("Create Master Password: ");
        scanf("%19s", master);
        lock(master);
        save();
    }
    else
    {
        fread(master, sizeof(master), 1, fp);
        fread(&total, sizeof(total), 1, fp);
        fread(list, sizeof(list), 1, fp);
        fclose(fp);
    }
}

int main()
{
    char text[20];
    char letters[] = "abcdefghijklmnopqrstuvwxyz0123456789";
    char choice = '0';
    int i;

    srand(time(NULL));
    load();

    /* login */
    printf("Enter Master Password: ");
    scanf("%19s", text);
    lock(text);

    if (strcmp(text, master) != 0)
    {
        printf("Wrong password!\n");
        return 0;
    }

    /* menu */
    while (choice != '5')
    {
        printf("\n1.Add  2.View  3.Search  4.Generate  5.Exit\n");
        printf("Enter choice: ");
        scanf(" %c", &choice);

        if (choice == '1' && total < 50)
        {
            printf("Website: ");
            scanf("%19s", list[total].website);
            printf("Username: ");
            scanf("%19s", list[total].username);
            printf("Password: ");
            scanf("%19s", list[total].password);
            lock(list[total].password);
            total++;
            save();
            printf("Saved!\n");
        }

        if (choice == '2')
        {
            for (i = 0; i < total; i++)
            {
                lock(list[i].password);     /* unlock */
                printf("%s  %s  %s\n", list[i].website, list[i].username, list[i].password);
                lock(list[i].password);     /* lock again */
            }
        }

        if (choice == '3')
        {
            printf("Website: ");
            scanf("%19s", text);

            for (i = 0; i < total; i++)
            {
                if (strcmp(list[i].website, text) == 0)
                {
                    lock(list[i].password);
                    printf("%s  %s  %s\n", list[i].website, list[i].username, list[i].password);
                    lock(list[i].password);
                }
            }
        }

        if (choice == '4')
        {
            printf("New password: ");
            for (i = 0; i < 10; i++)
            {
                printf("%c", letters[rand() % 36]);
            }
            printf("\n");
        }
    }

    return 0;
}
