#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int main()
{
    FILE *fp = fopen("latlonfile.csv", "r");
    FILE *foutput = fopen("68010366.csv", "w");
    char str[50];
    float lat[10], lon[10];

    int index = 0;

    if (fgets(str, sizeof(str), fp) == NULL)
    {
        return 0;
    }

    fprintf(foutput,"%s",str);

    while (fgets(str, sizeof(str), fp) != NULL)
    {
        str[strcspn(str, "\n")] = 0;

        char *token;

        token = strtok(str, ",");

        if (token != NULL)
        {
            token = strtok(NULL, ",");
        }

        if (token != NULL)
        {
            lat[index] = strtof(token, NULL);
            token = strtok(NULL, ",");
        }

        if (token != NULL)
        {
            lon[index] = strtof(token, NULL);
            token = strtok(NULL, ",");
        }

        char command[500];
        snprintf(command, sizeof(command),
                 "curl -s \"https://nominatim.openstreetmap.org/reverse?format=json&lat=%f&lon=%f\"",
                 lat[index], lon[index]);


        FILE *filep = popen(command, "r");

        char buffer[1024] = {};

        fgets(buffer,sizeof(buffer), filep);

        pclose(filep);

        char *Name = strstr(buffer,"display_name");

        sscanf(Name, "%[^\"]",Name);

        Name += strlen("display_name\":\"");

        char *endptr = strchr(Name,'"');
        *endptr = '\0';

        fprintf(foutput,"%d,%f,%f,\"%s\"\n",index+1,lat[index],lon[index],Name);
        index++;
    }

    fclose(fp);
    fclose(foutput);

    return 0;
}
