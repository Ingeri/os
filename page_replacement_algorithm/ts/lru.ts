declare const require: (id: string) => {
    runStandalone(algorithm: "LRU"): number;
};
declare const process: { exitCode?: number };

process.exitCode = require("./pra.ts").runStandalone("LRU");
