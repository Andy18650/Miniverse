#include <stdlib.h>
#include <stdio.h>
#include <time.h>

#include "testground.h"

char blocks[256*256*256];

void test(){
    static time_t currentTime=0;
    srand(0);
    int last = 0;
    for (int i = 0;i<1000000000;i++){
        int r = rand() & 0xff;
        if(r<<16+r<<8+r > 256*256*256){
            printf("%x,%x,%x,%x,%x\n",r,r*256,r<<8,r*65536,r<<16);
            printf("error!%x,%x,%x,%x\n",r,r*65536+r*256+r,(r<<16)+(r<<8)+r,256*256*256);
            return;
        }
        char block = blocks[r<<16+r<<8+r];
        if(currentTime!=time(NULL)){
		    currentTime = time(NULL);
		    printf("counter: %d\n",i-last);
            last = i;
	    }
    }

}