const EMPTY = -1;
export function simulate(pages: number[], frameCount: number, onStep: Function) {
    const frames = Array<number>(frameCount).fill(EMPTY);
    let hits = 0, faults = 0;
    pages.forEach((page, step) => {
        const hit = frames.includes(page);
        if (hit) hits++;
        else {
            faults++;
            let target = frames.indexOf(EMPTY);
            if (target === -1) {
                const uses = frames.map((value) => {
                    const index = pages.indexOf(value, step + 1);
                    return index === -1 ? pages.length : index;
                });
                target = uses.indexOf(Math.max(...uses));
            }
            frames[target] = page;
        }
        onStep(step, page, frames, hit);
    });
    return { frames, hits, faults };
}
