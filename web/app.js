const output = document.querySelector("#output");
const form = document.querySelector("#command-form");
const input = document.querySelector("#command-input");

function writeOutput(text) {
  const cleanText = String(text).replace(/\x1b\[[0-9;]*m/g, "");
  output.textContent += `${cleanText}\n`;
  output.parentElement.scrollTop = output.parentElement.scrollHeight;
}

try {
  const { default: createDirSim } = await import("./dirsim.js");
  const dirsim = await createDirSim({
    print: writeOutput,
    printErr: writeOutput
  });

  dirsim.ccall("dirs_init", null, [], []);
  writeOutput("Bienvenue dans DirSim. Tapez « help » pour afficher les commandes.");
  input.disabled = false;
  input.focus();

  form.addEventListener("submit", (event) => {
    event.preventDefault();
    const line = input.value;
    input.value = "";
    output.textContent += `\n$ ${line}\n`;

    const result = dirsim.ccall("dirs_execute", "number", ["string"], [line]);
    if (result === -1) {
      writeOutput("Session terminée.");
      input.disabled = true;
    }
  });
} catch (error) {
  writeOutput(`Impossible de charger DirSim : ${error.message}`);
  console.error(error);
}
