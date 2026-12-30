let audioCtx: AudioContext | null = null;

function getContext() {
  if (typeof window === 'undefined') return null;
  if (!audioCtx) {
    const AudioContext = window.AudioContext || window.webkitAudioContext;
    if (AudioContext) {
      audioCtx = new AudioContext();
    }
  }
  if (audioCtx && audioCtx.state === 'suspended') {
    audioCtx.resume().catch(() => {});
  }
  return audioCtx;
}

function playTone(freq: number, duration: number, type: OscillatorType = 'triangle', volume = 0.12, delay = 0) {
  const ctx = getContext();
  if (!ctx) return;

  const start = ctx.currentTime + delay;
  const osc = ctx.createOscillator();
  const gain = ctx.createGain();

  osc.type = type;
  osc.frequency.setValueAtTime(freq, start);
  osc.frequency.exponentialRampToValueAtTime(Math.max(40, freq * 0.55), start + duration);

  gain.gain.setValueAtTime(volume, start);
  gain.gain.exponentialRampToValueAtTime(0.001, start + duration);

  osc.connect(gain);
  gain.connect(ctx.destination);

  osc.start(start);
  osc.stop(start + duration);
}

export type SoundKind = 'move' | 'capture' | 'castle' | 'check' | 'checkmate' | 'illegal';

export function playSound(kind: SoundKind, enabled = true) {
  if (!enabled) return;

  switch (kind) {
    case 'capture':
      playTone(190, 0.11, 'sawtooth', 0.1);
      playTone(120, 0.14, 'triangle', 0.14, 0.02);
      break;
    case 'castle':
      playTone(280, 0.08, 'triangle', 0.12, 0);
      playTone(330, 0.09, 'triangle', 0.12, 0.11);
      break;
    case 'check':
      playTone(540, 0.14, 'sine', 0.12, 0);
      playTone(680, 0.18, 'sine', 0.1, 0.09);
      break;
    case 'checkmate':
      playTone(440, 0.18, 'triangle', 0.14, 0);
      playTone(554, 0.18, 'triangle', 0.14, 0.13);
      playTone(659, 0.35, 'triangle', 0.16, 0.26);
      break;
    case 'illegal':
      playTone(130, 0.12, 'square', 0.06, 0);
      break;
    case 'move':
    default:
      playTone(260, 0.075, 'triangle', 0.12);
      break;
  }
}
