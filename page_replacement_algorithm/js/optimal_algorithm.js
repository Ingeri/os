"use strict";
const EMPTY = -1;
function simulate(pages, frameCount, onStep) {
    const frames = Array(frameCount).fill(EMPTY);
    let hits = 0, faults = 0;
    pages.forEach((page, step) => {
        const isHit = frames.includes(page);
        if (isHit) hits++;
        else {
            faults++;
            let target = frames.indexOf(EMPTY);
            if (target === -1) {
                const nextUses = frames.map((resident) => {
                    const index = pages.indexOf(resident, step + 1);
                    return index === -1 ? pages.length : index;
                });
                target = nextUses.indexOf(Math.max(...nextUses));
            }
            frames[target] = page;
        }
        onStep(step, page, frames, isHit);
    });
    return { frames, hits, faults };
}
module.exports = { simulate };
