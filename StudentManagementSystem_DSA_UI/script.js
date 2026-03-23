const form = document.getElementById("studentForm");
const tbody = document.getElementById("tbody");
const searchInput = document.getElementById("search");
const sortSelect = document.getElementById("sort");
const resetBtn = document.getElementById("resetBtn");
const clearAllBtn = document.getElementById("clearAll");
const countEl = document.getElementById("count");
const toastEl = document.getElementById("toast");

const KEY = "sms_students_dsa_ui_v1";

function toast(msg){
  toastEl.textContent = msg;
  toastEl.classList.add("show");
  setTimeout(()=>toastEl.classList.remove("show"), 1600);
}

function load(){
  try{ return JSON.parse(localStorage.getItem(KEY)) || []; }
  catch{ return []; }
}

function save(students){
  localStorage.setItem(KEY, JSON.stringify(students));
}

function grade(m){
  m = Number(m);
  if (m >= 90) return "A";
  if (m >= 75) return "B";
  if (m >= 60) return "C";
  if (m >= 40) return "D";
  return "F";
}

function sortStudents(students){
  const mode = sortSelect.value;
  const copy = [...students];

  const by = {
    rollAsc: (a,b)=>a.roll-b.roll,
    rollDesc:(a,b)=>b.roll-a.roll,
    marksAsc:(a,b)=>a.marks-b.marks,
    marksDesc:(a,b)=>b.marks-a.marks,
    nameAsc:(a,b)=>a.name.localeCompare(b.name),
    nameDesc:(a,b)=>b.name.localeCompare(a.name),
  }[mode];

  return copy.sort(by);
}

function filterStudents(students){
  const q = searchInput.value.trim().toLowerCase();
  if(!q) return students;
  return students.filter(s =>
    String(s.roll).includes(q) || s.name.toLowerCase().includes(q)
  );
}

function gradePill(g){
  const map = {
    A: "rgba(34,197,94,.95)",
    B: "rgba(59,130,246,.95)",
    C: "rgba(234,179,8,.95)",
    D: "rgba(249,115,22,.95)",
    F: "rgba(239,68,68,.95)",
  };
  const dot = map[g] || map.F;
  return `<span class="pill"><span class="dot" style="background:${dot}"></span>${g}</span>`;
}

function esc(str){
  return String(str)
    .replaceAll("&","&amp;").replaceAll("<","&lt;")
    .replaceAll(">","&gt;").replaceAll('"',"&quot;")
    .replaceAll("'","&#039;");
}

function render(){
  let students = load();
  students = sortStudents(students);
  students = filterStudents(students);

  tbody.innerHTML = "";
  for(const s of students){
    const tr = document.createElement("tr");
    tr.innerHTML = `
      <td>${s.roll}</td>
      <td>${esc(s.name)}</td>
      <td>${s.marks}</td>
      <td>${gradePill(s.grade)}</td>
      <td class="right"><button class="btn danger" data-roll="${s.roll}">Delete</button></td>
    `;
    tbody.appendChild(tr);
  }

  const total = load().length;
  countEl.textContent = `${total} student${total===1?"":"s"}`;
}

form.addEventListener("submit", (e)=>{
  e.preventDefault();
  const roll = Number(document.getElementById("roll").value);
  const name = document.getElementById("name").value.trim();
  const marks = Number(document.getElementById("marks").value);

  if(!roll || !name || Number.isNaN(marks)) return toast("Fill all fields");
  if(marks < 0 || marks > 100) return toast("Marks must be 0-100");

  const students = load();
  if(students.some(s => s.roll === roll)) return toast("Roll already exists");

  students.push({ roll, name, marks, grade: grade(marks) });
  save(students);
  form.reset();
  toast("Student added");
  render();
});

resetBtn.addEventListener("click", ()=>{
  form.reset();
  toast("Form reset");
});

searchInput.addEventListener("input", render);
sortSelect.addEventListener("change", render);

tbody.addEventListener("click", (e)=>{
  const btn = e.target.closest("button[data-roll]");
  if(!btn) return;
  const roll = Number(btn.dataset.roll);

  const students = load().filter(s => s.roll !== roll);
  save(students);
  toast("Deleted");
  render();
});

clearAllBtn.addEventListener("click", ()=>{
  if(!confirm("Clear all students?")) return;
  localStorage.removeItem(KEY);
  toast("Cleared");
  render();
});

render();
