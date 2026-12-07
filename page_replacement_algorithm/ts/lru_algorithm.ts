const EMPTY = -1;
export function simulate(pages: number[], frameCount: number, onStep: Function) {
    const frames = Array<number>(frameCount).fill(EMPTY), lastUsed = Array<number>(frameCount).fill(-1);
    let hits = 0, faults = 0;
    pages.forEach((page, step) => {
        const index = frames.indexOf(page), hit = index !== -1;
        if (hit) { hits++; lastUsed[index] = step; }
        else {
            faults++;
            let target = frames.indexOf(EMPTY);
            if (target === -1) target = lastUsed.indexOf(Math.min(...lastUsed));
            frames[target] = page; lastUsed[target] = step;
        }
        onStep(step, page, frames, hit);
    });
    return { frames, hits, faults };
}
