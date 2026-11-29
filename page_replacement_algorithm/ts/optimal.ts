declare const require: (id: string) => {
    runStandalone(algorithm: "OPTIMAL"): number;
};
declare const process: { exitCode?: number };

process.exitCode = require("./pra.ts").runStandalone("OPTIMAL");
