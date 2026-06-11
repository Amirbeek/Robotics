import processing.serial.*;


Serial myPort;

void setup() {
  myPort = new Serial(this, "/dev/ttyACM0");
  
}

void draw(){
  myPort.write("B");
  delay(1000);
}
