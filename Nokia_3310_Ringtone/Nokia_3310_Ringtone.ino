#define BUZZER_PIN 8

// Note frequencies (Hz)
#define NOTE_CS5 554
#define NOTE_D5  587
#define NOTE_E5  659
#define NOTE_FS5 740
#define NOTE_GS5 831
#define NOTE_A5  880
#define NOTE_B5  988
#define NOTE_CS6 1109
#define NOTE_D6  1175
#define NOTE_E6  1319

// Nokia 3310 melody notes
int melody[] = {
  NOTE_E6, NOTE_D6, NOTE_FS5, NOTE_GS5,
  NOTE_CS6, NOTE_B5, NOTE_D5, NOTE_E5,
  NOTE_B5, NOTE_A5, NOTE_CS5, NOTE_E5,
  NOTE_A5
};

// Note durations: 4 = quarter note, 8 = eighth note, 2 = half note
int durations[] = {
  8, 8, 4, 4,
  8, 8, 4, 4,
  8, 8, 4, 4,
  2
};

int tempo = 180; // Beats per minute

void setup() {
  pinMode(BUZZER_PIN, OUTPUT);
}

void loop() {
  playNokiaTune();
  delay(2000); // 2-second pause between rings
}

void playNokiaTune() {
  int wholeNote = (60000 * 4) / tempo;
  int totalNotes = sizeof(melody) / sizeof(melody[0]);

  for (int i = 0; i < totalNotes; i++) {
    int noteDuration = wholeNote / durations[i];
    
    // Play note for 90% of its duration for crisp separation
    tone(BUZZER_PIN, melody[i], noteDuration * 0.9);
    delay(noteDuration);
    noTone(BUZZER_PIN);
  }
}
