#include <Arduino.h>
#include <SPI.h>
#include <Adafruit_GFX.h>
#include <Adafruit_ILI9341.h>
#include <XPT2046_Touchscreen.h>
#include <Preferences.h>

// Reference profile: common ESP32-2432S028R ILI9341 + XPT2046 only.
// Confirm the exact PCB before use. Do not attach any expansion boards.
constexpr int LCD_CS=15,LCD_DC=2,LCD_BL=21,LCD_CLK=14,LCD_MOSI=13,LCD_MISO=12;
constexpr int TP_CS=33,TP_CLK=25,TP_MOSI=32,TP_MISO=39;
SPIClass lcdBus(HSPI), touchBus(VSPI);
Adafruit_ILI9341 lcd(&lcdBus,LCD_DC,LCD_CS,-1);
XPT2046_Touchscreen touch(TP_CS);
Preferences prefs;
constexpr uint16_t BG=0x0842,PANEL=0x1124,GREEN=0xAFE0,CYAN=0x07FF,WHITE=0xFFFF,PURPLE=0xA81F;
const char *names[]={"Locksmith","Key Workshop","Safe Care","Display","Device Info","Settings"};
const char *checklists[][3]={
 {"Confirm service consent","Record model and condition","Review manufacturer guide"},
 {"Clean measuring tools","Check blank inventory","Record manual measurements"},
 {"Check battery condition","Inspect keypad housing","Consult official service docs"}
};
bool checked[3][3]={},pressedBefore=false,dimmed=false,calibrating=false,swapped=false;
bool coordsValid=false;
int page=-1,calStep=0,rawX0=0,rawX1=0,rawY0=0,rawY1=0,colorIndex=0;
TS_Point points[3];
uint32_t lastAnnouncement=0;
constexpr int calibrationX[3]={25,295,25},calibrationY[3]={42,42,205};
const uint16_t patterns[]={ILI9341_RED,ILI9341_GREEN,ILI9341_BLUE,ILI9341_WHITE,ILI9341_BLACK};

void textAt(int x,int y,const char *s,uint16_t color=WHITE,uint8_t size=1){
 lcd.setTextWrap(false); lcd.setTextSize(size); lcd.setTextColor(color); lcd.setCursor(x,y); lcd.print(s);
}
void centered(int x,int y,const char *s,uint16_t color=WHITE,uint8_t size=1){
 textAt(x-(int)strlen(s)*3*size,y,s,color,size);
}
void banner(){
 lcd.fillScreen(BG);
 lcd.drawLine(11,6,25,20,GREEN);lcd.drawLine(25,6,11,20,CYAN);
 textAt(34,7,"H3XCORE",GREEN,2);textAt(137,12,"SPECTRAL X",CYAN);
 lcd.drawFastHLine(8,30,304,GREEN);
}
void footer(const char *label="READY"){
 lcd.drawFastHLine(8,217,304,GREEN);textAt(10,225,label,GREEN);textAt(239,225,"OFFLINE",CYAN);
}
void tile(int x,int y,int w,int h,uint16_t accent){
 lcd.fillRoundRect(x,y,w,h,7,PANEL);lcd.drawRoundRect(x,y,w,h,7,GREEN);
 lcd.drawRoundRect(x+1,y+1,w-2,h-2,7,accent);
}
void glyph(int i,int x,int y,uint16_t c){
 switch(i){
 case 0: lcd.drawRoundRect(x-11,y-16,22,24,9,c);lcd.fillRoundRect(x-15,y-2,30,22,4,c);lcd.fillCircle(x,y+7,4,BG);break;
 case 1: lcd.drawCircle(x-12,y-7,7,c);lcd.drawLine(x-6,y-1,x+14,y+15,c);lcd.drawLine(x+4,y+8,x+9,y+2,c);lcd.drawLine(x+10,y+13,x+15,y+7,c);break;
 case 2: lcd.drawRoundRect(x-18,y-14,36,30,4,c);lcd.drawCircle(x,y+1,9,c);lcd.drawLine(x-5,y+1,x+5,y+1,c);lcd.drawLine(x,y-4,x,y+6,c);break;
 case 3: lcd.drawRoundRect(x-18,y-13,36,23,3,c);lcd.drawLine(x,y+10,x,y+16,c);lcd.drawLine(x-10,y+16,x+10,y+16,c);break;
 case 4: lcd.drawRoundRect(x-13,y-13,26,26,3,c);for(int q=-8;q<=8;q+=8){lcd.drawLine(x+q,y-18,x+q,y-13,c);lcd.drawLine(x+q,y+13,x+q,y+18,c);}centered(x,y-7,"i",c,2);break;
 default: lcd.fillCircle(x,y,15,c);lcd.fillCircle(x,y,6,BG);for(int a=0;a<4;a++){int dx=(a%2?13:0),dy=(a%2?0:13);lcd.fillRect(x+dx-3,y+dy-3,6,6,c);lcd.fillRect(x-dx-3,y-dy-3,6,6,c);}break;
 }
}
void button(int x,int y,int w,int h,const char *s,uint16_t c=GREEN){
 tile(x,y,w,h,c);centered(x+w/2,y+(h-8)/2,s,WHITE);
}
void announce(){
 Serial.println("H3XCORE_ID {\"brand\":\"Spectral X\",\"firmware\":\"H3XCORE\",\"status\":\"experimental\",\"profile\":\"CYD reference display only\"}");
 lastAnnouncement=millis();
}
void showCalibration(){
 banner();textAt(9,37,"TOUCH CALIBRATION",WHITE);
 centered(160,100,"Tap the cyan cross, then release",CYAN);
 char buf[24];snprintf(buf,sizeof(buf),"Point %d / 3",calStep+1);centered(160,120,buf);
 int x=calibrationX[calStep],y=calibrationY[calStep];
 lcd.drawLine(x-7,y,x+7,y,CYAN);lcd.drawLine(x,y-7,x,y+7,CYAN);lcd.drawCircle(x,y,9,CYAN);
 footer("CALIBRATING");
}
void startCalibration(){
 calibrating=true;calStep=0;coordsValid=false;showCalibration();
}
bool calibrationValid(){
 return abs(rawX1-rawX0)>100&&abs(rawY1-rawY0)>100&&
 rawX0>=0&&rawX1>=0&&rawY0>=0&&rawY1>=0&&
 rawX0<=4095&&rawX1<=4095&&rawY0<=4095&&rawY1<=4095;
}
void saveCalibration(){
 if(prefs.begin("h3xcore",false)){
  prefs.putBool("swap",swapped);prefs.putInt("x0",rawX0);prefs.putInt("x1",rawX1);
  prefs.putInt("y0",rawY0);prefs.putInt("y1",rawY1);prefs.putBool("valid",true);prefs.end();
 }
}
void loadCalibration(){
 if(prefs.begin("h3xcore",true)){
   coordsValid=prefs.getBool("valid",false);swapped=prefs.getBool("swap",false);
   rawX0=prefs.getInt("x0",0);rawX1=prefs.getInt("x1",0);rawY0=prefs.getInt("y0",0);rawY1=prefs.getInt("y1",0);prefs.end();
 } coordsValid=coordsValid&&calibrationValid();
}
void drawPage(){
 banner();
 if(page<0){
  for(int i=0;i<6;i++){int x=8+(i%3)*104,y=40+(i/3)*86;uint16_t c=i%3==0?GREEN:i%3==1?CYAN:PURPLE;
   tile(x,y,96,78,c);glyph(i,x+48,y+28,c);centered(x+48,y+58,names[i]);}
 }else{
  button(256,4,56,22,"BACK",CYAN);textAt(10,37,names[page],CYAN);
  if(page<3){
   for(int i=0;i<3;i++){int y=57+i*48;tile(10,y,300,40,GREEN);
    textAt(18,y+16,checklists[page][i]);lcd.drawRect(284,y+12,16,16,CYAN);
    if(checked[page][i])lcd.fillRect(287,y+15,10,10,GREEN);}
   textAt(10,206,"Workshop checklist only",CYAN);
  }else if(page==3){
   button(10,57,147,34,"NEXT COLOR");button(163,57,147,34,"TOUCH GRID",CYAN);
   if(colorIndex==5){
    for(int x=10;x<=310;x+=30)lcd.drawFastVLine(x,100,100,CYAN);
    for(int y=100;y<=200;y+=20)lcd.drawFastHLine(10,y,300,CYAN);
   }else lcd.fillRect(10,100,300,100,patterns[colorIndex]);
   lcd.drawRect(10,100,300,100,WHITE);
  }else if(page==4){
   char buf[64];snprintf(buf,sizeof(buf),"Chip: %s",ESP.getChipModel());textAt(12,64,buf,WHITE,2);
   snprintf(buf,sizeof(buf),"Heap: %lu KB",(unsigned long)(ESP.getFreeHeap()/1024));textAt(12,100,buf,WHITE,2);
   snprintf(buf,sizeof(buf),"Flash: %lu MB",(unsigned long)(ESP.getFlashChipSize()/1048576));textAt(12,136,buf,WHITE,2);
   textAt(12,178,"RF-Hat not enabled",CYAN);textAt(12,194,"Experimental hardware profile",WHITE);
  }else{
   button(10,60,300,42,dimmed?"BRIGHTNESS: DIM":"BRIGHTNESS: NORMAL");
   button(10,116,300,42,"RECALIBRATE TOUCH",CYAN);textAt(12,180,"No cloud, radios or expansion drivers",WHITE);
  }
 }footer();
}
void setup(){
 Serial.begin(115200);announce();pinMode(LCD_BL,OUTPUT);digitalWrite(LCD_BL,HIGH);
 lcdBus.begin(LCD_CLK,LCD_MISO,LCD_MOSI,LCD_CS);lcd.begin();lcd.setRotation(1);
 touchBus.begin(TP_CLK,TP_MISO,TP_MOSI,TP_CS);touch.begin(touchBus);
 lcd.fillScreen(BG);lcd.drawLine(140,40,180,80,GREEN);lcd.drawLine(180,40,140,80,CYAN);
 centered(160,100,"H3XCORE",GREEN,4);centered(160,139,"BY SPECTRAL X",CYAN,2);
 for(int w=0;w<=280;w+=14){lcd.fillRect(20,180,w,5,GREEN);delay(30);}
 loadCalibration();if(coordsValid)drawPage();else startCalibration();
}
void loop(){
 if(millis()-lastAnnouncement>=3000)announce();
 bool pressed=touch.touched();
 if(pressed&&!pressedBefore){
  delay(25);TS_Point p=touch.getPoint();
  if(calibrating){
   points[calStep++]=p;
   if(calStep<3)showCalibration();
   else{
    swapped=abs(points[1].y-points[0].y)>abs(points[1].x-points[0].x);
    rawX0=swapped?points[0].y:points[0].x;rawX1=swapped?points[1].y:points[1].x;
    rawY0=swapped?points[0].x:points[0].y;rawY1=swapped?points[2].x:points[2].y;
    coordsValid=calibrationValid();
    if(coordsValid){saveCalibration();calibrating=false;page=-1;drawPage();}else startCalibration();
   }
  }else if(coordsValid){
   int x=constrain(map(swapped?p.y:p.x,rawX0,rawX1,25,295),0,319);
   int y=constrain(map(swapped?p.x:p.y,rawY0,rawY1,42,205),0,239);
   if(page<0&&x>=8&&x<312&&y>=40&&y<212){int col=(x-8)/104,row=(y-40)/86;if(col<3&&row<2)page=row*3+col;drawPage();}
   else if(page>=0&&x>=256&&y<31){page=-1;drawPage();}
   else if(page>=0&&page<3&&y>=57&&y<201){int k=(y-57)/48;if(k<3)checked[page][k]=!checked[page][k];drawPage();}
   else if(page==3&&y>=57&&y<=91){colorIndex=x<160?(colorIndex+1)%5:5;drawPage();}
   else if(page==3&&colorIndex==5&&y>=100&&y<=200){lcd.fillCircle(x,y,3,GREEN);}
   else if(page==5&&y>=60&&y<=102){dimmed=!dimmed;analogWrite(LCD_BL,dimmed?80:255);drawPage();}
   else if(page==5&&y>=116&&y<=158){startCalibration();}
  }
 }
 pressedBefore=pressed;delay(15);
}
