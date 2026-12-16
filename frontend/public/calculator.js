const resultsContainer = document.getElementById("resultsContainer");
const finderForm = document.getElementById("finderForm");

const JAVA_VERSIONS = {
  "26.3": 35,
  "26.2": 34,
  "26.1": 33,
  "1.21.11": 32,
  "1.21.6": 30,
  "1.21.1": 26,
  "1.20": 25,
};

const BEDROCK_VERSIONS = {
  "1.19.0": 11900,
  "1.20.0": 12000,
  "1.21.0": 12100,
  "1.21.90": 12190,
  "1.21.130": 121130,
  "1.26.10": 12610,
  "1.26.30": 12630,
  "1.26.50": 12650,
};

const EDITION_VERSIONS = {
  java: JAVA_VERSIONS,
  bedrock: BEDROCK_VERSIONS,
};

const editionSelect = document.getElementById("edition");
const versionSelect = document.getElementById("version");
const worldTypeSelect = document.getElementById("worldType");
const accuracyNote = document.getElementById("accuracyNote");
const resultsMessage = document.getElementById("resultsMessage");

let showingVersionNotice = false;
const showResultsMessage = (text) => {
  resultsMessage.textContent = text;
  resultsMessage.classList.toggle("hidden", !text);
};

const isBedrock119 = () => {
  return editionSelect.value === "bedrock" && versionSelect.value === "1.19.0";
};

const updateVersionMessage = () => {
  if (isBedrock119()) {
    showResultsMessage("This version does not have silence trims");
    showingVersionNotice = true;
    resultsContainer.innerHTML = "";
  } else if (showingVersionNotice) {
    showResultsMessage("");
    showingVersionNotice = false;
  }
};

const updateEditionUi = () => {
  const edition = editionSelect.value;
  const versions = EDITION_VERSIONS[edition] || JAVA_VERSIONS;
  versionSelect.innerHTML = "";
  for (const version of Object.keys(versions)) {
    const option = document.createElement("option");
    option.textContent = version;
    option.value = version;
    versionSelect.appendChild(option);
  }

  const isBedrock = edition === "bedrock";
  const versionGroup = versionSelect.parentElement;
  const worldTypeGroup = worldTypeSelect.parentElement;
  worldTypeSelect.disabled = isBedrock;
  worldTypeGroup.style.display = isBedrock ? "none" : "";
  versionGroup.classList.toggle("col-span-3", !isBedrock);
  versionGroup.classList.toggle("col-span-6", isBedrock);
  if (accuracyNote) {
    accuracyNote.textContent = isBedrock
      ? "Bedrock support is experimental. Please keep in mind this tool is not 100% accurate."
      : "Please keep in mind this tool is not 100% accurate";
  }
  updateVersionMessage();
};

editionSelect.addEventListener("change", updateEditionUi);
versionSelect.addEventListener("change", updateVersionMessage);
updateEditionUi();

const CHEST_STRUCT_SIZE = 8 * 3;
const MAX_CHESTS = 500; // change this in the c source code too.

const bufferSize = MAX_CHESTS * CHEST_STRUCT_SIZE;

let find_silence_trims;

// n makes it bigint
let seed = null;
let centerX = null;
let centerZ = null;
let rangeX = null;
let rangeZ = null;
let version = null;
let edition = "java";
let largeBiomes = false;

let positions = [];

let bufferPtr;
Module.onRuntimeInitialized = function () {
  bufferPtr = Module._malloc(bufferSize);
  find_silence_trims = Module.cwrap(
    "find_silence_trims_with_biomes",
    "number", // return type
    // seed, centerX, centerZ, rangeX, rangeZ, mc, output, largeBiomes
    ["bigint", "number", "number", "number", "number", "number", "number", "number"],
  );

  // console.log('Result via cwrap:', find_silence_trims(31, 0, 0, 10000, 10000, MC_1_21_11));
};

const calculatePositions = () => {
  const matches = find_silence_trims(
    seed,
    centerX,
    centerZ,
    rangeX,
    rangeZ,
    EDITION_VERSIONS[edition][version],
    bufferPtr,
    Number(largeBiomes),
  );
  console.log(
    `results for seed ${seed} ${edition} version ${version} is ${matches} matches`,
  );
  // chest position x y and z are all int64
  const heap64 = Module.HEAP64;
  const wordOffset = bufferPtr >> 3; // divide by 2^3 = 8

  positions = [];
  for (let i = 0; i < matches; i++) {
    const idx = wordOffset + i * (CHEST_STRUCT_SIZE / 8);
    const x = Number(heap64[idx]);
    const y = Number(heap64[idx + 1]);
    const z = Number(heap64[idx + 2]);
    positions.push({ x, y, z });
  }

  //   console.log("Chest positions:", positions);

  // DONT do this if youre going to use the same ptr more than once.
  // Module._free(bufferPtr);
};

finderForm.addEventListener("submit", (event) => {
  event.preventDefault();
  // console.log(event.target);
  const formData = new FormData(event.target);
  const d = {};
  for (a of [...formData.entries()]) {
    const k = a[0];
    const v = a[1];
    d[k] = v;
  }

  // assume we have valid data bcuz this is a client side only tool.
  seed = BigInt(d["seed"]);
  centerX = d["centerX"];
  centerZ = d["centerZ"];
  rangeX = d["rangeX"];
  rangeZ = d["rangeZ"];
  edition = d["edition"] || "java";
  version = d["version"];
  largeBiomes =
    edition === "java" && d["worldType"] === "large-biomes";

  if (
    EDITION_VERSIONS[edition] === undefined ||
    EDITION_VERSIONS[edition][version] === undefined
  ) {
    console.error(`Unsupported Minecraft version: ${edition} ${version}`);
    return;
  }

  if (edition === "bedrock" && version === "1.19.0") {
    resultsContainer.innerHTML = "";
    showResultsMessage("This version does not have silence trims");
    showingVersionNotice = true;
    return;
  }

  showingVersionNotice = false;
  calculatePositions();

  console.log(positions);
  /*
    <div class="result">
      <div>
        <button><CopyOutline /></button>
      </div>
      <div><span>X </span> 2000</div>
      <div><span>Y </span> -50</div>
      <div><span>Z </span> -3000</div>
      <div>
        <label class="toggle-btn">
          <input type="checkbox" class="disable-toggle" />
          <span class="checkmark"></span>
        </label>
      </div>
    </div>
  */

  const copyOutlineSVG =
    '<svg xmlns="http://www.w3.org/2000/svg" width="1em" height="1em" viewBox="0 0 24 24"><path d="M0 0h24v24H0z" fill="none" /><g fill="none" stroke="currentColor" stroke-linecap="round" stroke-linejoin="round" stroke-width="2"><path d="M8 4v12a2 2 0 0 0 2 2h8a2 2 0 0 0 2-2V7.242a2 2 0 0 0-.602-1.43L16.083 2.57A2 2 0 0 0 14.685 2H10a2 2 0 0 0-2 2" /><path d="M16 18v2a2 2 0 0 1-2 2H6a2 2 0 0 1-2-2V9a2 2 0 0 1 2-2h2" /></g></svg>';
  const tickSVG =
    '<svg xmlns="http://www.w3.org/2000/svg" width="1em" height="1em" viewBox="0 0 16 16"><path d="M0 0h16v16H0z" fill="none" /><polyline fill="none" stroke="currentColor" stroke-linecap="round" stroke-linejoin="round" stroke-width="1.5" points="2.75 8.75 6.25 12.25 13.25 4.75" /></svg>';

  resultsContainer.innerHTML = "";
  showResultsMessage(
    positions.length === 0
      ? "Couldnt find any chests, consider increasing the range"
      : "",
  );

  for (let i = 0; i < positions.length; i++) {
    const p = positions[i];

    const result = document.createElement("div");
    result.classList.add("result");

    const copyCol = document.createElement("div");
    const copyBtn = document.createElement("button");
    copyBtn.type = "button";
    copyBtn.innerHTML = copyOutlineSVG;
    copyBtn.className = "copy-btn";
    copyBtn.addEventListener("click", (e) => {
      e.stopPropagation();
      const coords = `${p.x} ${p.y} ${p.z}`;
      navigator.clipboard
        .writeText(coords)
        .then(() => {
          copyBtn.innerHTML = tickSVG;
          setTimeout(() => (copyBtn.innerHTML = copyOutlineSVG), 800);
        })
        .catch((err) => console.error("Copy failed", err));
    });
    copyCol.appendChild(copyBtn);

    const xCol = document.createElement("div");
    xCol.innerHTML = `<span>X</span> ${p.x}`;
    const yCol = document.createElement("div");
    yCol.innerHTML = `<span>Y</span> ${p.y}`;
    const zCol = document.createElement("div");
    zCol.innerHTML = `<span>Z</span> ${p.z}`;

    const toggleCol = document.createElement("div");
    const label = document.createElement("label");
    label.className = "toggle-btn";

    const checkbox = document.createElement("input");
    checkbox.type = "checkbox";
    checkbox.className = "disable-toggle";

    const checkmark = document.createElement("span");
    checkmark.className = "checkmark";

    label.appendChild(checkbox);
    label.appendChild(checkmark);
    toggleCol.appendChild(label);

    checkbox.addEventListener("change", function () {
      result.classList.toggle("disabled", this.checked);
    });

    result.appendChild(copyCol);
    result.appendChild(xCol);
    result.appendChild(yCol);
    result.appendChild(zCol);
    result.appendChild(toggleCol);

    resultsContainer.appendChild(result);
  }
});

