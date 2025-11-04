#include <Audio.h>
#include <Wire.h>
#include <SPI.h>
#include <SD.h>
#include <SerialFlash.h>

// GUItool: begin automatically generated code
AudioSynthWaveform waveform1;  //xy=329,158
AudioOutputI2S i2s1;           //xy=484,158
AudioConnection patchCord1(waveform1, 0, i2s1, 0);
AudioConnection patchCord2(waveform1, 0, i2s1, 1);
AudioControlSGTL5000 sgtl5000_1;  //xy=186,48
// GUItool: end automatically generated code

int ledPins[4] = { 29, 30, 31, 32 };

int tempoPin = A17;
int tempo;

int notePins[4] = { A10, A11, A12, A13 };
int potNote;
int note;

int octaveSwitch = 34;
int octaveVal;

int wavePin = A16;
int waveform;
int waveforms[4] = { WAVEFORM_SINE, WAVEFORM_TRIANGLE, WAVEFORM_SQUARE, WAVEFORM_SAWTOOTH };

int snapSwitch = 35;
bool snapState;

void setup() {
  // put your setup code here, to run once:
  AudioMemory(12);  //always include this when using the Teensy Audio Library even if you don't know what it is yet!
  sgtl5000_1.enable();
  sgtl5000_1.volume(0.5);
  waveform1.begin(WAVEFORM_SINE);
  waveform1.amplitude(0.2);  //amplitude (volume) can be 0 to 1 and this is usually a good volume for headphones
  waveform1.frequency(262);  // play middle C frequency

  pinMode(tempoPin, INPUT);

  for (int i = 0; i < 4; i++) {
    pinMode(ledPins[i], OUTPUT);
    pinMode(notePins[i], INPUT);
  }
  
  pinMode(wavePin, INPUT);
}

void checkOctave() {
  if (digitalRead(octaveSwitch) == HIGH) {
    octaveVal = 2;
  }

  else {
    octaveVal = 1;
  }
}

void checkSnap(){
  if(digitalRead(snapSwitch) == HIGH){
    for(int i = 0; i < 4; i ++){
      note = map(analogRead(notePins[i]), 0, 1023, 0, 12);
      int snapNote = 261.6 * pow(2, note / 12.0);
      digitalWrite(ledPins[i], HIGH);
      waveform1.frequency(snapNote * octaveVal);
      delay(tempo);
      digitalWrite(ledPins[i], LOW);
    }
  }

  else{
    for(int i = 0; i < 4; i ++){
      note = map(analogRead(notePins[i]), 0, 1023, 261, 523);
      digitalWrite(ledPins[i], HIGH);
      waveform1.frequency(note * octaveVal);
      delay(tempo);
      digitalWrite(ledPins[i], LOW);
    }
  }
}

void loop() {
  tempo = analogRead(tempoPin);
  checkOctave();
  waveform = map(analogRead(wavePin), 0, 1023, 0, 3);
  waveform1.begin(waveforms[waveform]);
  checkSnap();
}