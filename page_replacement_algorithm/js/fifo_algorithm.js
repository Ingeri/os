"use strict";
const EMPTY = -1;
function simulate(pages, frameCount, onStep) {
    const frames = Array(frameCount).fill(EMPTY);
    let nextIndex = 0, hits = 0, faults = 0;
    pages.forEach((page, step) => {
        const isHit = frames.includes(page);
        if (isHit) hits++;
        else { faults++; frames[nextIndex] = page; nextIndex = (nextIndex + 1) % frameCount; }
        onStep(step, page, frames, isHit);
    });
    return { frames, hits, faults };
}
module.exports = { simulate };
