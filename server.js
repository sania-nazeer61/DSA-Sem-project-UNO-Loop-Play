
const express = require("express");
const path = require("path");
const { spawn } = require("child_process");
const readline = require("readline");

const app = express();
const PORT = 3000;

app.use(express.json());
app.use(express.static(path.join(__dirname, "frontend")));

// ======================================
// START C++ API PROCESS
// ======================================

console.log("Starting C++ API...");

const cppPath = path.join(__dirname, "api", "uno_api.exe");

const cpp = spawn(cppPath, [], {
    cwd: __dirname,
    windowsHide: true,
    stdio: ["pipe", "pipe", "pipe"]
});

let cppReady = false;
let pendingRequests = [];
let requestQueue = [];
let processingRequest = false;

console.log("C++ API PID:", cpp.pid);

// ======================================
// READ C++ OUTPUT
// ======================================

const output = readline.createInterface({
    input: cpp.stdout
});

output.on("line", (line) => {

    console.log("C++ Response:", line);

    try {

        const response = JSON.parse(line);

        if (pendingRequests.length > 0) {

            const request = pendingRequests.shift();

            clearTimeout(request.timeout);

            request.res.json(response);

        } else {

            console.log("No pending request for C++ response.");

        }

    } catch (error) {

        console.log("Invalid C++ response:", line);

    }

    processingRequest = false;

    processNextRequest();

});

// ======================================
// C++ ERROR HANDLING
// ======================================

cpp.stderr.on("data", (data) => {

    console.error("C++ Error:", data.toString());

});

cpp.on("spawn", () => {

    cppReady = true;

    console.log("C++ API started successfully!");

    processNextRequest();

});

cpp.on("error", (error) => {

    cppReady = false;

    console.error("C++ API failed to start:", error.message);

});

cpp.on("exit", (code, signal) => {

    cppReady = false;

    processingRequest = false;

    console.log("C++ API exited!");
    console.log("Exit code:", code);
    console.log("Signal:", signal);

    while (pendingRequests.length > 0) {

        const request = pendingRequests.shift();

        clearTimeout(request.timeout);

        if (!request.res.headersSent) {

            request.res.status(503).json({
                status: "error",
                message: "C++ API disconnected"
            });

        }

    }

    while (requestQueue.length > 0) {

        const request = requestQueue.shift();

        if (!request.res.headersSent) {

            request.res.status(503).json({
                status: "error",
                message: "C++ API disconnected"
            });

        }

    }

});

// ======================================
// PROCESS REQUEST QUEUE
// ======================================

function processNextRequest() {

    if (!cppReady) {
        return;
    }

    if (processingRequest) {
        return;
    }

    if (requestQueue.length === 0) {
        return;
    }

    if (!cpp.stdin.writable || cpp.stdin.destroyed) {

        console.error("C++ input stream is unavailable.");

        return;

    }

    processingRequest = true;

    const currentRequest = requestQueue.shift();

    const pendingRequest = {
        res: currentRequest.res,
        timeout: null
    };

    pendingRequest.timeout = setTimeout(() => {

        const index = pendingRequests.indexOf(pendingRequest);

        if (index !== -1) {

            pendingRequests.splice(index, 1);

        }

        if (!currentRequest.res.headersSent) {

            currentRequest.res.status(504).json({
                status: "error",
                message: "C++ API response timeout"
            });

        }

        processingRequest = false;

        processNextRequest();

    }, 10000);

    pendingRequests.push(pendingRequest);

    const command = JSON.stringify(currentRequest.body) + "\n";

    console.log("Sending to C++:", command.trim());

    cpp.stdin.write(command, (error) => {

        if (error) {

            console.error("C++ write error:", error.message);

        }

    });

}

// ======================================
// EXPRESS TEST ROUTES
// ======================================

app.get("/api/test", (req, res) => {

    res.json({
        message: "UNO Express Server Running!",
        status: "success"
    });

});

app.get("/check-route", (req, res) => {

    res.send("Updated UNO server is working!");

});

// ======================================
// C++ PROCESS STATUS
// ======================================

app.get("/api/status", (req, res) => {

    res.json({

        cppReady: cppReady,

        stdinWritable: cpp.stdin.writable,

        stdinDestroyed: cpp.stdin.destroyed,

        stdoutDestroyed: cpp.stdout.destroyed,

        processId: cpp.pid,

        exitCode: cpp.exitCode,

        signalCode: cpp.signalCode,

        pendingRequests: pendingRequests.length,

        queuedRequests: requestQueue.length,

        processingRequest: processingRequest

    });

});

// ======================================
// SEND COMMAND TO C++
// ======================================

app.post("/api/command", (req, res) => {

    if (!cppReady) {

        return res.status(503).json({

            status: "error",

            message: "C++ API process is not running."

        });

    }

    if (!cpp.stdin.writable || cpp.stdin.destroyed) {

        return res.status(503).json({

            status: "error",

            message: "C++ input stream is unavailable."

        });

    }

    requestQueue.push({

        body: req.body,

        res: res

    });

    processNextRequest();

});

// ======================================
// START EXPRESS SERVER
// ======================================

app.listen(PORT, () => {

    console.log("==============================");

    console.log("UNO: LOOP & PLAY SERVER");

    console.log("==============================");

    console.log(`Server: http://localhost:${PORT}`);

});
