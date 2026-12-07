const EMPTY = -1;
export function simulate(pages: number[], frameCount: number, onStep: Function) {
    const frames = Array<number>(frameCount).fill(EMPTY);
    let next = 0, hits = 0, faults = 0;
    pages.forEach((page, step) => {
        const hit = frames.includes(page);
        if (hit) hits++;
        else { faults++; frames[next] = page; next = (next + 1) % frameCount; }
        onStep(step, page, frames, hit);
    });
    return { frames, hits, faults };
}
