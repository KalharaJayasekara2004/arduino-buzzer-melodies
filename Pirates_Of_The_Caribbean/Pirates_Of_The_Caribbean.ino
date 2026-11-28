#define BUZZER_PIN 8
#define REST 0

// Note frequencies (Hz)
#define NOTE_A4  440
#define NOTE_C5  523
#define NOTE_D5  587
#define NOTE_E5  659
#define NOTE_F5  698
#define NOTE_G5  784
#define NOTE_A5  880
#define NOTE_AS5 932

// "He's a Pirate" melody
int melody[] = {
  // Pickup
  NOTE_A4, NOTE_D5,

  // Part 1
  NOTE_D5, NOTE_D5, NOTE_E5, NOTE_F5,
  NOTE_F5, NOTE_F5, NOTE_G5, NOTE_E5,
  NOTE_D5, NOTE_C5, NOTE_D5, NOTE_A4, NOTE_D5,

  NOTE_D5, NOTE_D5, NOTE_F5, NOTE_G5,
  NOTE_G5, NOTE_G5, NOTE_A5, NOTE_AS5,
  NOTE_A5, NOTE_G5, NOTE_A5, NOTE_D5, NOTE_D5,

  NOTE_E5, NOTE_F5, NOTE_F5, NOTE_G5,
  NOTE_A5, NOTE_D5, NOTE_D5, NOTE_F5,
  NOTE_E5, NOTE_E5, NOTE_F5, NOTE_D5,
  NOTE_E5, REST,    NOTE_A4, NOTE_D5,

  // Part 2 (Repeat & Finale)
  NOTE_D5, NOTE_D5, NOTE_E5, NOTE_F5,
  NOTE_F5, NOTE_F5, NOTE_G5, NOTE_E5,
  NOTE_D5, NOTE_C5, NOTE_D5, NOTE_A4, NOTE_D5,

  NOTE_D5, NOTE_D5, NOTE_F5, NOTE_G5,
  NOTE_G5, NOTE_G5, NOTE_A5, NOTE_AS5,
  NOTE_A5, NOTE_G5, NOTE_A5, NOTE_D5, NOTE_D5,

  NOTE_E5, NOTE_F5, NOTE_F5, NOTE_G5,
  NOTE_A5, NOTE_D5, NOTE_D5, NOTE_F5,
  NOTE_E5, NOTE_D5, NOTE_E5, NOTE_C5,
  NOTE_D5
};

// Note durations: 4 = quarter, 8 = eighth
// Negative values represent dotted notes (-4 = dotted quarter, -2 = dotted half)
int durations[] = {
  8, 8,

  4, 8, 4, 8,
  4, 8, 4, 8,
  8, 8, 4, 8, 8,

  4, 8, 4, 8,
  4, 8, 4, 8,
  8, 8, 8, 4, 8,

  4, 8, 4, 8,
  4, 8, 4, 8,
  4, 8, 4, 8,
  -4, 8, 8, 8,

  4, 8, 4, 8,
  4, 8, 4, 8,
  8, 8, 4, 8, 8,

  4, 8, 4, 8,
  4, 8, 4, 8,
  8, 8, 8, 4, 8,

  4, 8, 4, 8,
  4, 8, 4, 8,
  4, 8, 4, 8,
  -2
};

int tempo = 205; // Beats per minute

void setup() {
  pinMode(BUZZER_PIN, OUTPUT);
}

void loop() {
  playPiratesTheme();
  delay(2000); // 2-second pause before repeating
}

void playPiratesTheme() {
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
      // 85% note length gives crisp separation on fast repeated notes
      tone(BUZZER_PIN, melody[i], noteDuration * 0.85);
    }

    delay(noteDuration);
    noTone(BUZZER_PIN);
  }
}
