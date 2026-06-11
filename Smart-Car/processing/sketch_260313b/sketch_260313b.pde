// Credit to

import processing.serial.*; 
import java.awt.event.KeyEvent;
import java.io.IOException;

Serial myPort;

String angle="";
String distance="";
String data="";
String noObject;
float pixsDistance;
int iAngle, iDistance;
int index1=0;
int index2=0;

void setup() {
  size(800, 600);
  smooth();
  myPort = new Serial(this, "/dev/ttyACM0", 9600);
  myPort.bufferUntil('.');
}

void draw() {

  fill(98,245,31);

  // motion blur effect
  noStroke();
  fill(0,4);
  rect(0,0,width,600);

  fill(98,245,31);

  drawRadar();
  drawLine();
  drawObject();
  drawText();
}

void serialEvent (Serial myPort) {

  data = myPort.readStringUntil('.');
  data = data.substring(0,data.length()-1);

  index1 = data.indexOf(",");

  angle = data.substring(0,index1);
  distance = data.substring(index1+1,data.length());

  // convert to integers
  iAngle = int(angle);
  iDistance = int(distance);
}

void drawRadar() {

  pushMatrix();
  translate(width/2,500);
  noFill();
  strokeWeight(2);
  stroke(98,245,31);

  arc(0,0,900,900,PI,TWO_PI);
  arc(0,0,700,700,PI,TWO_PI);
  arc(0,0,500,500,PI,TWO_PI);
  arc(0,0,300,300,PI,TWO_PI);

  line(-width/2,0,width/2,0);
  line(0,0,(-width/2)*cos(radians(30)),(-width/2)*sin(radians(30)));
  line(0,0,(-width/2)*cos(radians(60)),(-width/2)*sin(radians(60)));
  line(0,0,(-width/2)*cos(radians(90)),(-width/2)*sin(radians(90)));
  line(0,0,(-width/2)*cos(radians(120)),(-width/2)*sin(radians(120)));
  line(0,0,(-width/2)*cos(radians(150)),(-width/2)*sin(radians(150)));
  line((-width/2)*cos(radians(30)),0,width/2,0);

  popMatrix();
}

void drawObject() {

  pushMatrix();
  translate(width/2,500);
  strokeWeight(9);
  stroke(255,10,10);

  pixsDistance = iDistance*11.25;

  if(iDistance<40){

    line(pixsDistance*cos(radians(iAngle)),
    -pixsDistance*sin(radians(iAngle)),
    475*cos(radians(iAngle)),
    -475*sin(radians(iAngle)));

  }

  popMatrix();
}

void drawLine() {

  pushMatrix();
  strokeWeight(4);
  stroke(30,250,60);
  translate(width/2,500);

  line(0,0,
  475*cos(radians(iAngle)),
  -475*sin(radians(iAngle)));

  popMatrix();
}

void drawText() {

  pushMatrix();

  if(iDistance>40){
    noObject="Out of Range";
  }
  else{
    noObject="In Range";
  }

  fill(0);
  noStroke();
  rect(0,500,width,height);

  fill(98,245,31);
  textSize(15);

  text("10cm",580,490);
  text("20cm",670,490);
  text("30cm",760,490);
  text("40cm",830,490);

  textSize(20);
  text("Object: "+noObject,160,540);
  text("Angle: "+iAngle+"°",490,540);
  text("Distance:",600,540);

  if(iDistance<40){
    text(iDistance+" cm",690,540);
  }

  textSize(15);

  fill(98,245,60);

  translate(width/2+1+width/2*cos(radians(30)),493-width/2*sin(radians(30)));
  rotate(radians(-60));
  text("30°",0,0);
  resetMatrix();

  translate(width/2+4+width/2*cos(radians(60)),496-width/2*sin(radians(60)));
  rotate(radians(-30));
  text("60°",0,0);
  resetMatrix();

  translate(width/2+8+width/2*cos(radians(90)),500-width/2*sin(radians(90)));
  rotate(radians(0));
  text("90°",0,0);
  resetMatrix();

  translate(width/2+14+width/2*cos(radians(120)),512-width/2*sin(radians(120)));
  rotate(radians(30));
  text("120°",0,0);
  resetMatrix();

  translate(width/2+20+width/2*cos(radians(150)),508-width/2*sin(radians(150)));
  rotate(radians(60));
  text("150°",0,0);

  popMatrix();
}
