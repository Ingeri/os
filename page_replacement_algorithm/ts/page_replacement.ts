declare const require: (id: string) => {
    runAll(): number;
};
declare const process: { exitCode?: number };

process.exitCode = require("./pra.ts").runAll();
