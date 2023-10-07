#include <stdlib.h>
#include <stdio.h>
#include <time.h>

#include "testground.h"

int main(){}

char blocks[256*256*256];

void test(){
    static time_t currentTime=0;
    srand(0);
    printf("hello\n");
    int last = 0;
    for (int i = 0;i<500000000;i++){
        unsigned char r = (unsigned char) rand();
        unsigned char s = (unsigned char) rand();
        unsigned char t = (unsigned char) rand();
        // printf("%x,%x,%x,%x\n",(unsigned int)r,(unsigned int)s,(unsigned int)t,((unsigned int)r<<16)+((unsigned int)s<<8)+(unsigned int)t);
        char block = blocks[((unsigned int)r*65536)+((unsigned int)s*256)+(unsigned int)t];//roughtly 38000000 accesses every second
        if(currentTime!=time(NULL)){
		    currentTime = time(NULL);
		    printf("counter: %d\n",i-last);
            last = i;
	    }
    }

}