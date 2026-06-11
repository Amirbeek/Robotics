import processing.serial.*;
Serial myPort;


int buttonW = 100;
int buttonH = 100;
int padding = 20;


void setup(){
  //myPort = new Serial(this, "/dev/ttyS4", 9600);
  myPort = new Serial(this, "/dev/ttyACM0", 115200);

  size(340, 340);
  
}

void draw(){
  background(255);
  drawDirectionPad();
}

void drawDirectionPad(){
  
  
  // Forward
  fill(255);
  rect(padding + buttonW, padding, buttonW, buttonH);
  fill(0);
  textAlign(CENTER, CENTER);
  text("Forward", padding +buttonW + buttonW/2, padding + buttonH/2);
  
  
  // Stop
  fill(255);
  rect(padding + buttonW, padding+buttonH, buttonW, buttonH);
  fill(0);
  textAlign(CENTER, CENTER);
  text("Stop", padding +buttonW + buttonW/2, padding +buttonH + buttonH/2);
  
  //Left
  fill(255);
  rect(padding, padding+buttonH, buttonW, buttonH);
  fill(0);
  textAlign(CENTER, CENTER);
  text("Left", padding  + buttonW/2, padding +buttonH + buttonH/2);
  
  //Lef
  //Right
  fill(255);
  rect(padding + (buttonW*2), padding + buttonH, buttonW, buttonH);
  fill(0);
  textAlign(CENTER, CENTER);
  text("Right", padding +buttonW*2 + buttonW/2, padding +buttonH + buttonH/2);
  
  //Back
  fill(255);
  rect(padding + buttonW, padding + (buttonH *2), buttonW, buttonH);
  fill(0);
  textAlign(CENTER, CENTER);
  text("Backward", padding +buttonW + buttonW/2, padding +buttonH*2 + buttonH/2);
}

void mousePressed(){
  if (mouseX > padding && mouseX < padding + (buttonW * 3) &&
      mouseY > padding && mouseY < padding + buttonH * 3){

    println("MOUSE PRESSED, MODE COORDINATES: ", mouseX, " ", mouseY); 

    // Forward (top middle)
    if (
      mouseX > padding + buttonW &&
      mouseX < padding + buttonW * 2 &&
      mouseY > padding &&
      mouseY < padding + buttonH
    ) {
      println("Forward");
      myPort.write("F\n");
    }

    // Stop (center)
    else if (
      mouseX > padding + buttonW &&
      mouseX < padding + buttonW * 2 &&
      mouseY > padding + buttonH &&
      mouseY < padding + buttonH * 2
    ) {
      println("Stop");
      myPort.write("S\n");
    }

    // Left (middle left)
    else if (
      mouseX > padding &&
      mouseX < padding + buttonW &&
      mouseY > padding + buttonH &&
      mouseY < padding + buttonH * 2
    ){
      println("Left");
      myPort.write("L\n");
    }  

    // Right (middle right)
    else if (
      mouseX > padding + buttonW * 2 &&
      mouseX < padding + buttonW * 3 &&
      mouseY > padding + buttonH &&
      mouseY < padding + buttonH * 2
    ){
      println("Right");
      myPort.write("R\n");
    }

    // Back (bottom middle)
    else if (
      mouseX > padding + buttonW &&
      mouseX < padding + buttonW * 2 &&
      mouseY > padding + buttonH * 2 &&
      mouseY < padding + buttonH * 3
    ){
      println("Back");
      myPort.write("B\n");
    }  
  }
}
