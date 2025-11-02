#include<stdio.h>
#include<windows.h>
#include<mmsystem.h>
#include<windows.h>
#include<Time.h>
#include<fileapi.h>
#include<stdlib.h>
#include<math.h>

char mainInput[100];
int fileCount = 0;
// Command input values, 1st, 2nd, 3rd, 4th words given from command line
char input1[20];
char input2[20];
char input3[20];
char input4[20];

struct TagData {

int itemNumber;
char tagList[100];

};

//SECTION 1
//UTILITY FUNCTIONS
//reserved

void countFiles()
{
    WIN32_FIND_DATAA    find;
    HANDLE    hFile;

    //out_str(strFile);
    int    nCount = 0;
    
    if((hFile=FindFirstFile("C:\\Users\\13Pat\\Pron\\*",&find)) != INVALID_HANDLE_VALUE)
    {
        while(FindNextFile(hFile,&find))
        {
            nCount++;
        }
        FindClose(hFile);        // must close  the handle
        nCount = nCount -5;
        fileCount = nCount;
    } else {
        printf("\nFilecount error, sorry, kid :\\");
    }
}

struct TagData listNum(int vidNum)
{
    struct TagData returnData;

    FILE *fptr; 
  
    // Open file 
    fptr = fopen("C:\\Users\\13Pat\\Pron\\Index.txt", "r"); 
    if (fptr == NULL) 
    { 
        printf("Cannot open file \n"); 
        exit(0); 
    } 

    // Read contents from file 
    char c[2] = {0};
    c[0]=fgetc(fptr); 
    char convNum[20]; 
    char lastChar;
    snprintf(convNum, sizeof(convNum), "%i", vidNum);
    // printf("\nvidNum: %i\n",vidNum);
    // printf("\nconvNum: %s\n",convNum);
    
    int cCheckFlag = 0;
    char numberBuffer[3];
    //Start of loop searching for number
    while (c[0] != EOF) 
    {
       
        if((c[0] == convNum[1] && lastChar == convNum[0])||(vidNum < 10 && c[0] == convNum[0]))
        {
            c[2] = c[0];
            c[0] = c[1];
            c[1] = c[2];
            c[2] = NULL;

            returnData.itemNumber = atoi(c);
            break;
        }

        c[1]=c[0];
        lastChar = c[0];
        c[0]=fgetc(fptr);
    }
    //End of loop searching for number
    //Check for if numbered item does not exist
    if(!returnData.itemNumber && returnData.itemNumber != 0)
    {
        printf("\nItem not found\n");
        return returnData;
    }
    
    c[0] = fgetc(fptr);
    int i = 0;
    
    //Clears return value... not that it could have changed...
    //But if you remove this line it breaks, so...
    //Just don't touch it! :)
    memset(returnData.tagList,0,sizeof(returnData.tagList));
    //Loop to copy tags to return value tag list
    while(c[0]!='@'&&i<100)
    {
        returnData.tagList[i] = c[0];
        c[0] = fgetc(fptr);
        i++;
    }
    //End loop
    
    //Return struct with the desired information packaged as an index number and string of tags
    return returnData;
}  

void findTagsIndex(char tag[20])
{
    struct TagData foundData;
    if(tag[0] >= '0' && tag[0] <= '9' )
    {
        foundData = listNum(atoi(tag));
        printf("\n%d%s\n",foundData.itemNumber, foundData.tagList);
    }else{
        if(tag[strlen(tag)+1]!=',')
        {
            tag[strlen(tag)] = ',';
            printf("\nTAG: %s\n",tag);
        }
        for(int i = 0; i<fileCount;i++ )
        {
            memset(foundData.tagList,0,sizeof(foundData.tagList));
            
            foundData = listNum(i);
            
            for(int j = 0; j<strlen(foundData.tagList);j++)
            {
                int testK;
                char bufferString[20];
                for(int k = 0; k<strlen(tag);k++)
                {
                    bufferString[k] = foundData.tagList[j+k];
                    testK=k;
                }
                
                if(!strcmp(bufferString,tag))
                {
                    printf("\n%d%s",foundData.itemNumber, foundData.tagList);
                    
                    break;
                }
                
            }
        }
        printf("\n");
    }

}

//Executed with plain list command, prints the contents of the index file to the terminal
void readIndex()
{
    //Checks if the list command has other arguments
    if(input2[0] != NULL)
    {
        findTagsIndex(input2);
        return;
    }

    //Begin read/print functions
    
    //The thing that holds the currently iterated char
    FILE *fptr; 
  
    // Open file 
    fptr = fopen("C:\\Users\\13Pat\\Pron\\Index.txt", "r"); 
    if (fptr == NULL) 
    { 
        printf("Cannot open file \n"); 
        exit(0); 
    } 

    // Read contents from file 

    //The current char
    char c = fgetc(fptr); 
    //Main loop
    while (c != EOF) 
    { 
        //Excludes linebreaker @ chars
        if(c!= '@')
        {
        //Prints and iterates
        printf ("%c", c); 
        }
        c = fgetc(fptr); 
    }
    printf("\nfile read and print completed\n");
}

//Chops up input into its constituent words
void separateInput()
{
    char passedInput[100];
    strcpy(passedInput, mainInput);
    int i = 0;
    int j = 0;
    while(passedInput[i]!=' '&&passedInput[i]!='\n')
    {
        input1[j] = passedInput[i];
        j++;
        i++;
        if(j>=20)
        {
            printf("\nJ iterator overflow at input1 parsing\n");
            exit;
        }
    }
    j=0;
    if(passedInput[i]==' ')
    {
        i++;
    }
    while(passedInput[i]!=' '&&passedInput[i]!='\n')
    {
        input2[j] = passedInput[i];
        j++;
        i++;
        if(j>=20)
        {
            printf("\nJ iterator overflow at input2 parsing\n");
            exit;
        }
    }
    j=0;
    if(passedInput[i]==' ')
    {
        i++;
    }
    while(passedInput[i]!=' '&&passedInput[i]!='\n')
    {
        // int j = 0;
        input3[j] = passedInput[i];
        j++;
        i++;
        if(j>=20)
        {
            printf("\nJ iterator overflow at input3 parsing\n");
            exit;
        }
    }
    j=0;
    if(passedInput[i]==' ')
    {
        i++;
    }
    while(passedInput[i]!=' '&&passedInput[i]!='\n')
    {
        // int j = 0;
        input4[j] = passedInput[i];
        j++;
        i++;
        if(j>=20)
        {
            printf("\nJ iterator overflow at input4 parsing\n");
            exit;
        }
    }
}

// Clears command input values, use after every input command
void clearInput()
{
    strcpy(input1, " ");
    strcpy(input2, " ");
    strcpy(input3, " ");
    strcpy(input4, " ");
}




//COMMAND FUNCTIONS
//PERFORMS ACTIONS FOR THE USER
//

int playVid(int vidNum)
{
    char vidString[100];
    sprintf(vidString, "C:\\Users\\13pat\\Pron\\%d.mp4",vidNum);
    ShellExecuteA(GetActiveWindow(),"open", vidString, NULL, NULL, SHOW_FULLSCREEN);
    // clearInput();
}


//Specialized function to handle play command
void playParser(char input[20])
{
    for(int i = 0; input[i]; i++)
    {
    input[i] = tolower(input[i]);
    }

    //Checks for "random" subcommand
    if(!strcmp(input,"rand") || !strcmp(input,"random"))
    {
        char *bufferNum[3];
        int input3Num = strtod(input3, &bufferNum);
        int videoArray[input3Num];

        int allNums[200];
        for(int i = 0; i<fileCount ; i++)
        {
            allNums[i] = i;
        }

        if(input3Num>fileCount)
        {
            printf("\nNot enough porn, please try again\n");
            exit(69);
        }

        for(int i = 0 ; i < input3Num ; i++)
        {
            int randFileNum;
            do 
            {
                randFileNum = rand()%fileCount;
                videoArray[i] = randFileNum;
            }
            while(allNums[randFileNum] == 201);
            allNums[randFileNum] = 201;
        }

        for(int i = 0 ; i < input3Num ; i++)
        {
            playVid(videoArray[i]);
        }
    } else {
        char *bufferNum[3];
        int inputNum = strtod(input, &bufferNum);
        playVid(inputNum);
    }
}

void chooseList(char input[20])
{
    for(int i = 0; input[i]; i++)
    {
    input[i] = tolower(input[i]);
    }

    char *bufferNum[3];
    int input2Num = strtod(input2, &bufferNum);
    int videoArray[input2Num];


    //Creates a list including all numbers from 0 to the file count
    int allNums[200];
    for(int i = 0; i<fileCount ; i++)
    {
        allNums[i] = i;
    }

    if(input2Num>fileCount)
    {
        printf("\nNot enough porn, please try again\n");
        exit(69);
    }

    char chooseInput[100];
    int randFileNum;
    int j = 0;
    for(int i = 0 ; i < input2Num ; i++)
    {
        while(chooseInput[0] != 'y' /*&& strcmp(chooseInput,"yes")*/)
        {
            tolower(chooseInput[0]);
            do 
            {
                randFileNum = rand()%(fileCount-1);
                videoArray[i] = randFileNum;
            }
            while(allNums[randFileNum] == 201);
            if(!strcmp(input3,"norepeats"))
            {
                printf("\nAttempt %d / %d",j,fileCount-3);
                allNums[randFileNum] = 201;
                if(j>=(fileCount-2))
                {
                    printf("\nNot enough porn :\\\n");
                    return;
                }
            }
            printf("\n(%d/%d) Watch %d? y/n\n",i,input2Num,randFileNum);
            printf("Tags%s\n",listNum(randFileNum).tagList);
            fgets(chooseInput,100,stdin);
            // printf("\nCHOOSEINPUT: %s\n",chooseInput);

            j++;
        }

        strcpy(chooseInput,"");
        videoArray[i] = randFileNum;

    }

    for(int i = 0 ; i < input2Num ; i++)
    {
        playVid(videoArray[i]);
    }

}

void parseInput(char input[20])
{
    for(int i = 0; input[i]; i++)
    {
    input[i] = tolower(input[i]);
    }

    if(!strcmp(input,"play"))
    {
        playParser(input2);
    } else if(!strcmp(input,"help"))
    {
        printf("\n-----Help Menu-----\nPlay:\n  (number) plays a specific video\n   rand/random (number) will play (number) random videos\n\nList:\n    shows list of all available videos and their tags\n     (tag) shows all videos with one specific tag\n\nChoose:\n   (number) will play (number) random videos,\n    but will require a 'y' input to select them\n\n   norepeats will remove repeat results from the selections given to you\n\nHelp prints this menu\n\n------------------\n");
    } else if(!strcmp(input,"list"))
    {
        readIndex();
    } else if(!strcmp(input,"choose"))
    {
        chooseList(input);
    } else {
        printf("\nInvalid Command\n");
    }
}

//
//MAIN FUNCTION
//

void main()
{
    srand(time(NULL));
    countFiles();

    printf("Welcome, Traveler!\nEnter \"Help\" if you are lost\n");
    while (1)
    {
        countFiles();
        // Gets input from user
        printf("Please enter a command:\n");
        fgets(mainInput,100,stdin);

        // Cuts up input into clauses
        separateInput();

        // Selects function based on primary clause
        parseInput(input1);

        // printf("\n1: %s\n2: %s\n3: %s\n4: %s\n", input1, input2, input3, input4);

        clearInput();

        countFiles();
    }

    playVid(2);
}
