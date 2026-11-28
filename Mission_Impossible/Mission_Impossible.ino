#define BUZZER_PIN 8
#define REST 0

// Note frequencies (Hz)
#define NOTE_F4  349
#define NOTE_FS4 370
#define NOTE_G4  392
#define NOTE_AS4 466
#define NOTE_C5  523
#define NOTE_CS5 554
#define NOTE_D5  587
#define NOTE_G5  784
#define NOTE_AS5 932
#define NOTE_C6  1047
#define NOTE_CS6 1109
#define NOTE_D6  1175

// Mission: Impossible theme melody
int melody[] = {
  // Iconic 5/4 bass ostinato (2x)
  NOTE_G4, NOTE_G4, NOTE_AS4, NOTE_C5,
  NOTE_G4, NOTE_G4, NOTE_F4,  NOTE_FS4,
  NOTE_G4, NOTE_G4, NOTE_AS4, NOTE_C5,
  NOTE_G4, NOTE_G4, NOTE_F4,  NOTE_FS4,

  // Main melody - Part 1 (descending)
  NOTE_AS5, NOTE_G5, NOTE_D5,  REST,
  NOTE_AS5, NOTE_G5, NOTE_CS5, REST,
  NOTE_AS5, NOTE_G5, NOTE_C5,  REST,
  NOTE_AS4, NOTE_C5, REST,

  // Bass ostinato bridge (1x)
  NOTE_G4, NOTE_G4, NOTE_AS4, NOTE_C5,
  NOTE_G4, NOTE_G4, NOTE_F4,  NOTE_FS4,

  // Main melody - Part 2 (ascending)
  NOTE_G5, NOTE_AS5, NOTE_D6,  REST,
  NOTE_G5, NOTE_AS5, NOTE_CS6, REST,
  NOTE_G5, NOTE_AS5, NOTE_C6,  REST,
  NOTE_AS5, NOTE_G5, NOTE_G4
};

// Note durations: 2 = half, 4 = quarter, 8 = eighth
// Negative values represent dotted notes (-4 = dotted quarter, -2 = dotted half)
int durations[] = {
  // Bass ostinato (3 + 3 + 2 + 2 eighth-note feel)
  -4, -4, 4, 4,
  -4, -4, 4, 4,
  -4, -4, 4, 4,
  -4, -4, 4, 4,

  // Main melody - Part 1
  8, 8, -2, 4,
  8, 8, -2, 4,
  8, 8, -2, 4,
  8, 8, 2,

  // Bass ostinato bridge
  -4, -4, 4, 4,
  -4, -4, 4, 4,

  // Main melody - Part 2
  8, 8, -2, 4,
  8, 8, -2, 4,
  8, 8, -2, 4,
  8, 8, 2
};

int tempo = 176; // Beats per minute

void setup() {
  pinMode(BUZZER_PIN, OUTPUT);
}

void loop() {
  playMissionImpossible();
  delay(2000); // 2-second pause before repeating
}

void playMissionImpossible() {
  int wholeNote = (60000 * 4) / tempo;
  int totalNotes = sizeof(melody) / sizeof(melody[0]);

  for (int i = 0; i < totalNotes; i++) {
    int divider = durations[i];
    int noteDuration = 0;

    if (divider > 0) {
      noteDuration = wholeNote / divider;
    } else if (divider < 0) {
      // Dotted notes are 1.5x their base duration
      noteDuration = (wholeNote / abs(divider)) * 1.5;
    }

    if (melody[i] != REST) {
      // 85% gate time gives punchy staccato on the repeated G4 bass notes
      tone(BUZZER_PIN, melody[i], noteDuration * 0.85);
    }

    delay(noteDuration);
    noTone(BUZZER_PIN);
  }
}
