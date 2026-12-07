"use strict";
const EMPTY = -1;
function simulate(pages, frameCount, onStep) {
    const frames = Array(frameCount).fill(EMPTY), lastUsed = Array(frameCount).fill(-1);
    let hits = 0, faults = 0;
    pages.forEach((page, step) => {
        const hitIndex = frames.indexOf(page), isHit = hitIndex !== -1;
        if (isHit) { hits++; lastUsed[hitIndex] = step; }
        else {
            faults++;
            let target = frames.indexOf(EMPTY);
            if (target === -1) target = lastUsed.indexOf(Math.min(...lastUsed));
            frames[target] = page; lastUsed[target] = step;
        }
        onStep(step, page, frames, isHit);
    });
    return { frames, hits, faults };
}
module.exports = { simulate };
