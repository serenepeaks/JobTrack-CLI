#include <stdio.h>
#include <string.h>

int main(void)
{
    int choice;

    while(1)
     {
        printf("1. Add a job\n");
        printf("2. View savedjobs\n");
        printf("3. Search jobs\n");
        printf("4.Update a job status\n");
        printf("5. Exit\n");
        printf("Choose an option: ");
        fflush(stdout);

        if(scanf("%d", &choice) != 1)   
         {  
            printf("Please enter 1 to 4.\n");
            return 1;
        }

        if(choice ==1) 
        {
            char company[100];
            char role[100];
            char status[50];

            printf("Company name: ");
            fflush(stdout);
            scanf(" %99[^\n]", company);

            printf("Job title: ");
            scanf(" %99[^\n]", role);
    
            printf("Status: ");
            fflush(stdout);
            scanf(" %49[^\n]", status);

            FILE *file = fopen("jobs.txt", "a");


            if (file == NULL)
             {
                printf("Could not open jobs.txt\n");
                continue;
            }

            fprintf(file, "Company: %s | Job title: %s | Status: %s\n", company, role, status);
            fclose(file);

            printf("Job saved!\n");

        } 
    
        else if(choice == 2) 
        {
            FILE *file = fopen("jobs.txt", "r");

            if (file == NULL)
            {
                printf("No saved jobs found yet. Add a job first.\n");
                continue;
            }

            char line[256];
            printf("\nSaved Jobs:\n");

            while (fgets(line, sizeof(line), file) != NULL) 
            {
                printf("%s", line);
            }

            fclose(file);

        } 
        else if(choice == 3)
        {
            char search[100];
            char line[256];
            int found = 0;

            printf("Enter company name or job title to search for: ");
            fflush(stdout);
            scanf(" %99[^\n]", search);

            FILE *file = fopen("jobs.txt", "r");

            if (file == NULL) 
            {
                printf("No saved jobs found yet. Add a job first.\n");
                continue;
            }

            printf("\nSearch Results:\n");

            while (fgets(line, sizeof(line), file) != NULL) 
            {
                if (strstr(line, search) != NULL) 
                {
                    printf("%s", line);
                    found = 1;
                }
            }

            if(found ==0)
            {
                printf("No matching job found.\n");
            }

            fclose(file);

        } 

        else if(choice == 4)
        {
            char targetCompany[100];
            char newStatus[50];
            char line[256];
            char updatedLine[256];
            int found = 0;

            printf("Enter the company name to update: ");
            fflush(stdout);
            scanf(" %99[^\n]", targetCompany);

            printf("Enter the new status: ");
            fflush(stdout);
            scanf(" %49[^\n]", newStatus);

            FILE *input = fopen("jobs.txt", "r");
            FILE *output = fopen("jobs-temp.txt", "w");

            if (input == NULL || output == NULL) 
            {
                printf("Could not open the job files.\n");
                if (input != NULL)
                {
                     fclose(input);
                }
                if (output != NULL)
                {
                     fclose(output);
                }

                continue;
            }

            while(fgets(line, sizeof(line), input) != NULL) 
            {
                char savedCompany[100];

                if (sscanf(line, "Company: %99[^|]", savedCompany) == 1) 
                {
                   size_t length = strlen(savedCompany);
                   while( length > 0 && savedCompany[length - 1] == ' ' )
                    {
                        savedCompany[length - 1] = '\0';
                        length--;
                    }

                    if (strcmp(savedCompany, targetCompany) == 0 && 
                        strstr(line, "| Job title: ") != NULL &&
                        strstr(line, "| Status: ") != NULL) 
                        {
                            char *statusStart = strstr(line, "| Status: ");
                            if (statusStart != NULL)
                            {
                                *statusStart = '\0';  
                                snprintf(updatedLine, sizeof(updatedLine), "%s | Status: %s\n", line, newStatus);
                                fputs(updatedLine, output);
                                found = 1;
                                continue;
                            }
                        }
                }
                
                fputs(line, output);
            }
            
            fclose(input);
            fclose(output);

            if (found)
            {
                remove("jobs.txt");
                rename("jobs-temp.txt", "jobs.txt");
                printf("Job status updated!\n");
            }
            else
            {
                remove("jobs-temp.txt");
                printf("No matching job found in the newer format was found.\n");
            }
                     
        }    
        else  if(choice == 5)
        {
            printf("Goodbye!\n");
            break;
        }
        else 
        {
            printf("Please choose 1,2,3,4, or 5.\n");
        }

    }
    return 0;
}