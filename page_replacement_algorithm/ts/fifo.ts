declare const require: (id: string) => {
    runStandalone(algorithm: "FIFO"): number;
};
declare const process: { exitCode?: number };

process.exitCode = require("./pra.ts").runStandalone("FIFO");
