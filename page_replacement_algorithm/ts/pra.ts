declare const require: (id: string) => {
    readFileSync(fd: number, encoding: "utf8"): string;
};
declare const process: {
    stdout: { write(text: string): void };
    stderr: { write(text: string): void };
};
declare const module: { exports: unknown };

const fs = require("node:fs");
const EMPTY = -1;
type Algorithm = "FIFO" | "LRU" | "OPTIMAL";
type Input = { pages: number[]; frameCount: number };
type Result = { frames: number[]; hits: number; faults: number };

function readInput(): Input | null {
    const tokens = fs.readFileSync(0, "utf8").trim().split(/\s+/).filter(Boolean);
    let position = 0;
    const readInteger = (): number | null => {
        if (position >= tokens.length || !/^-?\d+$/.test(tokens[position])) return null;
        const value = Number(tokens[position++]);
        return Number.isSafeInteger(value) ? value : null;
    };

    process.stdout.write("Enter number of page references: ");
    const count = readInteger();
    if (count === null || count <= 0) {
        process.stderr.write("Invalid number of references.\n");
        return null;
    }

    process.stdout.write("Enter number of frames: ");
    const frameCount = readInteger();
    if (frameCount === null || frameCount <= 0) {
        process.stderr.write("Invalid number of frames.\n");
        return null;
    }

    process.stdout.write(`Enter ${count} page numbers: `);
    const pages: number[] = [];
    for (let i = 0; i < count; i++) {
        const page = readInteger();
        if (page === null || page < 0) {
            process.stderr.write("Invalid page input; page numbers must be non-negative integers.\n");
            return null;
        }
        pages.push(page);
    }
    return { pages, frameCount };
}

function findIndex(values: number[], target: number): number {
    return values.indexOf(target);
}

function printFrames(frames: number[]): string {
    return `[${frames.map((page) => page === EMPTY ? " ." : ` ${page}`).join("")} ]`;
}

function simulate(pages: number[], frameCount: number, algorithm: Algorithm,
                  showTrace = true): Result {
    const frames = Array<number>(frameCount).fill(EMPTY);
    const lastUsed = Array<number>(frameCount).fill(-1);
    let nextIndex = 0;
    let hits = 0;
    let faults = 0;

    if (showTrace) {
        console.log(`\n--- ${algorithm === "OPTIMAL" ? "Optimal" : algorithm} Trace ---`);
    }
    for (let step = 0; step < pages.length; step++) {
        const page = pages[step];
        const hitIndex = findIndex(frames, page);
        const isHit = hitIndex !== -1;

        if (isHit) {
            hits++;
            if (algorithm === "LRU") lastUsed[hitIndex] = step;
        } else {
            faults++;
            let target: number;
            if (algorithm === "FIFO") {
                target = nextIndex;
                nextIndex = (nextIndex + 1) % frameCount;
            } else {
                target = findIndex(frames, EMPTY);
                if (target === -1 && algorithm === "LRU") {
                    target = 0;
                    for (let i = 1; i < frameCount; i++) {
                        if (lastUsed[i] < lastUsed[target]) target = i;
                    }
                } else if (target === -1) {
                    let farthestUse = -1;
                    for (let i = 0; i < frameCount; i++) {
                        let nextUse = pages.length;
                        for (let j = step + 1; j < pages.length; j++) {
                            if (pages[j] === frames[i]) {
                                nextUse = j;
                                break;
                            }
                        }
                        if (nextUse === pages.length) {
                            target = i;
                            break;
                        }
                        if (nextUse > farthestUse) {
                            farthestUse = nextUse;
                            target = i;
                        }
                    }
                }
            }
            frames[target] = page;
            if (algorithm === "LRU") lastUsed[target] = step;
        }

        if (showTrace) {
            const stepText = String(step + 1).padStart(2, " ");
            const pageText = String(page).padStart(2, " ");
            console.log(`Step ${stepText} | Page ${pageText} | ${printFrames(frames)} | ${isHit ? "Hit" : "Fault"}`);
        }
    }
    return { frames, hits, faults };
}

function printStandaloneSummary(name: string, result: Result, total: number): void {
    const hitRatio = result.hits / total;
    const faultRatio = result.faults / total;
    console.log(`\n========== ${name} RESULTS ==========`);
    console.log(`Final Frames : ${printFrames(result.frames)}`);
    console.log(`Hits         : ${result.hits}`);
    console.log(`Faults       : ${result.faults}`);
    console.log(`Hit Ratio    : ${hitRatio.toFixed(3)} (${(hitRatio * 100).toFixed(1)}%)`);
    console.log(`Fault Ratio  : ${faultRatio.toFixed(3)} (${(faultRatio * 100).toFixed(1)}%)`);
}

function printSummary(name: string, result: Result, total: number): void {
    const hitRatio = result.hits / total;
    const faultRatio = result.faults / total;
    console.log(`\n[${name}]`);
    console.log(`  Final Frames : ${printFrames(result.frames)}`);
    console.log(`  Hits         : ${result.hits} / ${total}  (Hit Ratio  : ${hitRatio.toFixed(3)} / ${(hitRatio * 100).toFixed(1)}%)`);
    console.log(`  Faults       : ${result.faults} / ${total}  (Fault Ratio: ${faultRatio.toFixed(3)} / ${(faultRatio * 100).toFixed(1)}%)`);
}

function runStandalone(algorithm: Algorithm): number {
    const input = readInput();
    if (input === null) return 1;
    const result = simulate(input.pages, input.frameCount, algorithm);
    printStandaloneSummary(algorithm === "OPTIMAL" ? "Optimal" : algorithm,
        result, input.pages.length);
    return 0;
}

function runAll(): number {
    const input = readInput();
    if (input === null) return 1;
    const fifo = simulate(input.pages, input.frameCount, "FIFO");
    const lru = simulate(input.pages, input.frameCount, "LRU");
    const optimal = simulate(input.pages, input.frameCount, "OPTIMAL");
    console.log("\n================ FINAL RESULTS ================");
    printSummary("FIFO", fifo, input.pages.length);
    printSummary("LRU", lru, input.pages.length);
    printSummary("Optimal", optimal, input.pages.length);
    return 0;
}

module.exports = { runStandalone, runAll };
