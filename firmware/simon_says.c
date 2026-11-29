
#include <xc.h>
#include <stdlib.h>
#include <stdbool.h>

#define _XTAL_FREQ 8000000

#include "config.h"

int roll(void);
bool idle(void);
void turnLED(int n);
void start(int n);
bool insideLevel(int speed,int hold,int arr[10],int level);
void win(int n);
void lose(int n);
void gameFinish(void);
int readButtons();
void beepOn(void);
void beepOff(void);



void main(void) {
    
    TRISC= 0X00;
    TRISB= 0X0F;
    OSCCON = 0X73;
    
    int array[10] = {0,0,0,0,0,0,0,0,0,0};
      
    beepOff();
    __delay_ms(500);
    
    while(1){

            
        while(idle()==false){
        array[0]=roll();
        array[1]=roll();
        array[2]=roll();
        array[3]=roll();
        array[4]=roll();
        array[5]=roll();
        array[6]=roll();
        array[7]=roll();
        array[8]=roll();
        array[9]=roll();
        }
        
        start(3);
        if(insideLevel(500,3000,array,1)){
            win(1);
            if(insideLevel(500,3000,array,2)){
                win(1);
                if(insideLevel(500,3000,array,3)){
                    win(1);
                    if(insideLevel(500,3000,array,4)){
                        win(1);
                        if(insideLevel(500,3000,array,5)){
                            win(1);
                            if(insideLevel(500,3000,array,6)){
                                win(1);
                                if(insideLevel(500,3000,array,7)){
                                    win(1);
                                    if(insideLevel(500,3000,array,8)){
                                        win(1);
                                        if(insideLevel(500,3000,array,9)){
                                            win(1);
                                            if(insideLevel(500,3000,array,10)){
                                                gameFinish();
                                            }
                                            else{
                                                lose(3);
                                            }
                                        }
                                        else{
                                                lose(3);
                                        }
                                    }
                                    else{
                                        lose(3);
                                    }
                                }
                                else{
                                    lose(3);
                                }
                            }
                            else{
                                lose(3);
                            }
                        }
                        else{
                            lose(3);
                            }
                    }
                    else{
                        lose(3);
                        }
                }
                else{
                    lose(3);
                    }
            }
            else{
                lose(3);
                }
        }
        else{
            lose(3);
        }
    }
    
    
    return;
}


int roll(void){
    int n = rand() % 4;    
    return n;    
}

/*
 * turn LEDs:
 * 0:yellow
 * 1:red
 * 2:blue
 * 3:green
 * 4:all on
 * 5:yellow red green (up or win)
 * 6:red blue green (down or lose)
 * else: all off
 */ 
void turnLED(int n){
    if(n==0){
        PORTCbits.RC0=1;
        PORTCbits.RC1=0;
        PORTCbits.RC2=0;
        PORTCbits.RC3=0;
    }
    else if(n==1){
        PORTCbits.RC0=0;
        PORTCbits.RC1=1;
        PORTCbits.RC2=0;
        PORTCbits.RC3=0;
    }
    else if(n==2){
        PORTCbits.RC0=0;
        PORTCbits.RC1=0;
        PORTCbits.RC2=1;
        PORTCbits.RC3=0;
    }
    else if(n==3){
        PORTCbits.RC0=0;
        PORTCbits.RC1=0;
        PORTCbits.RC2=0;
        PORTCbits.RC3=1;
    }
    else if(n==4){
        PORTCbits.RC0=1;
        PORTCbits.RC1=1;
        PORTCbits.RC2=1;
        PORTCbits.RC3=1;
    }
    else if(n==5){
        PORTCbits.RC0=1;
        PORTCbits.RC1=1;
        PORTCbits.RC2=0;
        PORTCbits.RC3=1;
    }
    else if(n==6){
        PORTCbits.RC0=0;
        PORTCbits.RC1=1;
        PORTCbits.RC2=1;
        PORTCbits.RC3=1;
    }
    else{
        PORTCbits.RC0=0;
        PORTCbits.RC1=0;
        PORTCbits.RC2=0;
        PORTCbits.RC3=0;
    }
}

void beepOn(){
    PORTCbits.RC4=1;
}
void beepOff(){
    PORTCbits.RC4=0;
}

int readButtons(){
    if(PORTBbits.RB0==1 && PORTBbits.RB1==0 && PORTBbits.RB2==0 && PORTBbits.RB3==0){
        beepOn();
        __delay_ms(500);
        beepOff();
        return 3;
    }
    else if(PORTBbits.RB0==0 && PORTBbits.RB1==1 && PORTBbits.RB2==0 && PORTBbits.RB3==0){
        beepOn();
        __delay_ms(500);
        beepOff();
        return 2;
    }
    else if(PORTBbits.RB0==0 && PORTBbits.RB1==0 && PORTBbits.RB2==1 && PORTBbits.RB3==0){
        beepOn();
        __delay_ms(500);
        beepOff();
        return 1;
    }
    else if(PORTBbits.RB0==0 && PORTBbits.RB1==0 && PORTBbits.RB2==0 && PORTBbits.RB3==1){
        beepOn();
        __delay_ms(500);
        beepOff();
        return 0;
    }
    else {
        return 4;
    }
    
}

bool idle(){
    for(int d=0;d<200;d++){
    turnLED(0);
    __delay_ms(1);
    if(readButtons()!=4){return true;}
    }
    for(int d=0;d<200;d++){
    turnLED(1);
    __delay_ms(1);
    if(readButtons()!=4){return true;}
    }
    for(int d=0;d<200;d++){
    turnLED(2);
    __delay_ms(1);
    if(readButtons()!=4){return true;}
    }
    for(int d=0;d<200;d++){
    turnLED(3);
    __delay_ms(1);
    if(readButtons()!=4){return true;}
    }
    return false;
}

void start(int n){
    int d=n;
    while(d>0){
    turnLED(4);
    __delay_ms(500);
    turnLED(10);
    __delay_ms(500);
    d--;
    }
}

void win(int n){
    int d=n;
    while(d>0){
    turnLED(5);
    beepOn();
    __delay_ms(100);
    beepOff();
    __delay_ms(100);
    beepOn();
    __delay_ms(100);
    beepOff();
    __delay_ms(100);
    beepOn();
    __delay_ms(100);
    beepOff();
    __delay_ms(100);
    beepOn();
    __delay_ms(100);
    beepOff();
    __delay_ms(100);
    beepOn();
    __delay_ms(100);
    beepOff();
    __delay_ms(100);
    turnLED(10);
    __delay_ms(500);
    d--;
    }
}

void lose(int n){
    int d=n;
    beepOn();
    while(d>0){
    turnLED(6);
    __delay_ms(500);
    turnLED(10);
    __delay_ms(500);
    d--;
    }
    beepOff();
}

void gameFinish(){
turnLED(0);
beepOff();
__delay_ms(250);
turnLED(1);
beepOn();
__delay_ms(250);
turnLED(2);
beepOff();
__delay_ms(250);
turnLED(3);
beepOn();
__delay_ms(500);
turnLED(2);
beepOff();
__delay_ms(250);
turnLED(1);
beepOn();
__delay_ms(250);
turnLED(0);
beepOff();
__delay_ms(250);
for(int e=0;e<5;e++){
    turnLED(4);
    beepOn();
    __delay_ms(500);
    turnLED(10);
    beepOff();
    __delay_ms(500);
}

turnLED(0);
beepOn();
__delay_ms(250);
turnLED(1);
beepOff();
__delay_ms(250);
turnLED(2);
beepOn();
__delay_ms(250);
turnLED(3);
beepOff();
__delay_ms(500);
turnLED(2);
beepOn();
__delay_ms(250);
turnLED(1);
beepOff();
__delay_ms(250);
turnLED(0);
beepOn();
__delay_ms(250);
for(int e=0;e<5;e++){
    turnLED(4);
    beepOff();
    __delay_ms(500);
    turnLED(10);
    beepOn();
    __delay_ms(500);
}
beepOff();
};

bool insideLevel(int speed,int hold,int arr[10],int level){
    int button=0;        
        __delay_ms(1000);
        
        for(int q=0;q<level;q++){
            for(int qq=0;qq<=speed;qq++){
            turnLED(arr[q]);
            __delay_ms(1);
            }
        turnLED(10);
        __delay_ms(200);
        }  
            for(int p=0;p<level;p++){
            for(int k=0;k<=hold;k++){
            button=readButtons();
            if(button==4){
                __delay_ms(1);
            }
            else if( button==arr[p]){
                __delay_ms(200);
                break;
                //return true;
            } 
            else if( button!=arr[p]){
                return false;
            }
            if(k==hold-1){
                return false;
            }      
            }      
            }
  
    return true;
};
