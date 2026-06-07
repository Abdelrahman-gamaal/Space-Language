const editor = document.getElementById("code-editor");

const lineNumbers = document.querySelector(".line-numbers");

const compileBtn = document.querySelector(".compile-btn");

const runBtn = document.querySelector(".run-btn");

const clearBtn = document.querySelector(".clear-btn");

const tokensBody = document.querySelector(".tokens-body");

const bytecodeBody = document.querySelector(".bytecode-body");

const consoleBody = document.querySelector(".console-body");

const astBody = document.querySelector(".ast-body");

/* ================= DEFAULT CODE ================= */

editor.value = `launch {

    cycle(unit i = 0; i < 5; i = i + 1) {

        transmit i;
    }
}`;

/* ================= LINE NUMBERS ================= */

function updateLineNumbers() {
  const lines = editor.value.split("\n").length;

  lineNumbers.innerHTML = "";

  for (let i = 1; i <= lines; i++) {
    lineNumbers.innerHTML += `${i}<br>`;
  }
}

updateLineNumbers();

editor.addEventListener("input", updateLineNumbers);

/* ================= TOKENS ================= */

function renderTokens() {
  tokensBody.innerHTML = "";

  const fakeTokens = [
    ["launch", "KEYWORD"],
    ["cycle", "KEYWORD"],
    ["unit", "DATATYPE"],
    ["i", "IDENTIFIER"],
    ["0", "NUMBER"],
    ["<", "OPERATOR"],
    ["5", "NUMBER"],
  ];

  fakeTokens.forEach((token) => {
    const item = document.createElement("div");

    item.className = "token-item";

    item.innerHTML = `
            <span>${token[0]}</span>
            <span>${token[1]}</span>
        `;

    tokensBody.appendChild(item);
  });
}

/* ================= BYTECODE ================= */

function renderBytecode() {
  bytecodeBody.innerHTML = "";

  const fakeBytecode = [
    ["0x0000", "PUSH", "0"],
    ["0x0001", "STORE", "i"],
    ["0x0002", "LABEL", "L0"],
    ["0x0003", "LOAD", "i"],
    ["0x0004", "PUSH", "5"],
    ["0x0005", "LT", ""],
    ["0x0006", "JMP_IF_FALSE", "L1"],
  ];

  fakeBytecode.forEach((line) => {
    const row = document.createElement("div");

    row.className = "byte-line";

    row.innerHTML = `
            <span>${line[0]}</span>
            <span>${line[1]}</span>
            <span>${line[2]}</span>
        `;

    bytecodeBody.appendChild(row);
  });
}

/* ================= AST ================= */

function renderAST() {
  astBody.innerHTML = `
    
    <ul class="tree">

        <li>
            <span>Program</span>

            <ul>

                <li>

                    <span>Launch</span>

                    <ul>

                        <li>

                            <span>Cycle</span>

                            <ul>

                                <li>
                                    <span>Declaration: i</span>
                                </li>

                                <li>
                                    <span>Operator: &lt;</span>
                                </li>

                                <li>
                                    <span>Assignment: i</span>
                                </li>

                                <li>
                                    <span>Command: transmit</span>
                                </li>

                            </ul>

                        </li>

                    </ul>

                </li>

            </ul>

        </li>

    </ul>
    `;
}

/* ================= COMPILE ================= */

compileBtn.addEventListener("click", () => {
  compileBtn.innerHTML = "⚡ Compiling...";

  compileBtn.classList.add("compile-loading");

  compileBtn.disabled = true;

  setTimeout(() => {
    renderTokens();

    renderBytecode();

    renderAST();

    consoleBody.innerHTML = `
            <div class="console-icon">✔</div>
            <p>Compilation Successful</p>
        `;

    compileBtn.innerHTML = "⚡ Compile";

    compileBtn.disabled = false;

    compileBtn.classList.remove("compile-loading");
  }, 1200);
});

/* ================= RUN ================= */

runBtn.addEventListener("click", () => {
  consoleBody.innerHTML = `
    
        <div style="color:#00ff9d;font-family:monospace">
            OUTPUT: 0 <br>
            OUTPUT: 1 <br>
            OUTPUT: 2 <br>
            OUTPUT: 3 <br>
            OUTPUT: 4
        </div>
    `;
});

/* ================= CLEAR ================= */

clearBtn.addEventListener("click", () => {
  editor.value = "";

  updateLineNumbers();

  tokensBody.innerHTML = "";

  bytecodeBody.innerHTML = "";

  astBody.innerHTML = "";

  consoleBody.innerHTML = `
        <div class="console-icon">⌲</div>
        <p>Ready to execute...</p>
    `;
});
/* ================= EDITOR SCROLL ================= */

editor.addEventListener("scroll", () => {
  lineNumbers.scrollTop = editor.scrollTop;
});

/* ================= TYPING GLOW ================= */

editor.addEventListener("focus", () => {
  document.querySelector(".editor-panel").style.boxShadow =
    "0 0 45px rgba(0,255,157,.15)";
});

editor.addEventListener("blur", () => {
  document.querySelector(".editor-panel").style.boxShadow = "";
});

/* ================= TERMINAL TYPE EFFECT ================= */

function typeConsole(text) {
  consoleBody.innerHTML = `
        <div id="typed-output"
        style="
        color:#00ff9d;
        font-family:monospace;
        line-height:1.8;
        ">
        </div>
    `;

  const output = document.getElementById("typed-output");

  let i = 0;

  const speed = 30;

  function typing() {
    if (i < text.length) {
      output.innerHTML += text.charAt(i);

      i++;

      setTimeout(typing, speed);
    }
  }

  typing();
}

/* ================= RUN BUTTON ================= */

runBtn.addEventListener("click", () => {
  typeConsole(`
OUTPUT: 0
OUTPUT: 1
OUTPUT: 2
OUTPUT: 3
OUTPUT: 4
    `);
});

/* ================= PARTICLES ================= */

function createParticle() {
  const particle = document.createElement("div");

  particle.className = "particle";

  particle.style.left = Math.random() * window.innerWidth + "px";

  particle.style.animationDuration = 3 + Math.random() * 5 + "s";

  particle.style.opacity = Math.random();

  document.body.appendChild(particle);

  setTimeout(() => {
    particle.remove();
  }, 8000);
}

setInterval(createParticle, 400);

/* ================= STARTUP ANIMATION ================= */

window.addEventListener("load", () => {
  document.querySelectorAll(".panel").forEach((panel, index) => {
    panel.style.opacity = "0";

    panel.style.transform = "translateY(30px)";

    setTimeout(() => {
      panel.style.transition = ".6s ease";

      panel.style.opacity = "1";

      panel.style.transform = "translateY(0px)";
    }, index * 120);
  });
});
