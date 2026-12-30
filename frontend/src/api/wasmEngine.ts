/** Loads the C++ chess engine compiled to WebAssembly (see backend/wasm). */
export interface WasmEngine {
  ccall(name: string, returnType: 'string', argTypes: 'string'[], args: string[]): string;
}

type Factory = () => Promise<WasmEngine>;

let engine: Promise<WasmEngine> | null = null;

export function loadEngine(): Promise<WasmEngine> {
  if (!engine) {
    const url = new URL('engine/chess_engine.js', document.baseURI).href;
    engine = import(/* @vite-ignore */ url)
      .then((mod: { default: Factory }) => mod.default())
      .catch((err: unknown) => {
        engine = null; // allow a retry
        throw err;
      });
  }
  return engine;
}

export async function callEngine(name: string, ...args: string[]): Promise<string> {
  const mod = await loadEngine();
  return mod.ccall(name, 'string', args.map(() => 'string' as const), args);
}
