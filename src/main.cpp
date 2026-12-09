#include <Arduino.h>
#include <WiFi.h>
#include <SD.h>
#include <ESPAsyncWebServer.h>
#include <ArduinoJson.h>
#include <FS.h>

// Wi-Fi credentials
const char* ssid = "YOUR_WIFI_SSID";
const char* password = "YOUR_WIFI_PASSWORD";

// SD card pin configuration (adjust based on your hardware)
const int SD_CS_PIN = 5;  // Default CS pin for many ESP32 boards

// Web server on port 80
AsyncWebServer server(80);

// HTML content (optimized for ESP32 memory)
const char* index_html = R"rawliteral(<!DOCTYPE html><html lang="en"><head><meta charset="UTF-8"><meta name="viewport" content="width=device-width, initial-scale=1.0"><title>ESP32 NAS</title> <script src="https://cdn.tailwindcss.com"></script> <script src="https://unpkg.com/lucide@latest"></script> <script>
tailwind.config = {
darkMode: 'class',
theme: {
extend: {
fontFamily: {
'sans': ['Inter', 'system-ui', 'sans-serif'],
},
backdropBlur: {
xs: '2px',
}
}
}
}
</script> <style>@import url('https://fonts.googleapis.com/css2?family=Inter:wght@300;400;500;600;700&display=swap');.glass{background:rgba(255,255,255,0.1);backdrop-filter:blur(10px);-webkit-backdrop-filter:blur(10px);border:1px solid rgba(255,255,255,0.2);}.glass-dark{background:rgba(0,0,0,0.3);backdrop-filter:blur(10px);-webkit-backdrop-filter:blur(10px);border:1px solid rgba(255,255,255,0.1);}.file-card{transition:all 0.3s cubic-bezier(0.4,0,0.2,1);}.file-card:hover{transform:translateY(-4px);box-shadow:0 20px 25px -5px rgba(0,0,0,0.3),0 10px 10px -5px rgba(0,0,0,0.2);}.nav-item{transition:all 0.2s ease;}.nav-item:hover{background:rgba(255,255,255,0.1);border-left:3px solid #3b82f6;padding-left:13px;}.upload-area{transition:all 0.3s ease;}.upload-area:hover{border-color:#3b82f6;background:rgba(59,130,246,0.05);}.upload-area.dragover{border-color:#10b981;background:rgba(16,185,129,0.1);transform:scale(1.02);}.progress-fill{transition:width 0.3s ease;}body{background:linear-gradient(135deg,#667eea 0%,#764ba2 25%,#f093fb 50%,#c471f5 75%,#667eea 100%);background-size:400% 400%;animation:gradient 15s ease infinite;}@keyframes gradient{0%{background-position:0% 50%;}50%{background-position:100% 50%;}100%{background-position:0% 50%;}}.sidebar{background:rgba(0,0,0,0.4);backdrop-filter:blur(20px);-webkit-backdrop-filter:blur(20px);}.main-content{background:rgba(0,0,0,0.2);backdrop-filter:blur(15px);-webkit-backdrop-filter:blur(15px);}.pulse-animation{animation:pulse 2s cubic-bezier(0.4,0,0.6,1) infinite;}@keyframes pulse{0%,100%{opacity:1;}50%{opacity:.5;}}.toast{position:fixed;bottom:20px;right:20px;transform:translateX(400px);transition:transform 0.3s ease-in-out;z-index:1000;}.toast.show{transform:translateX(0);}.toast-success{background:linear-gradient(135deg,#10b981 0%,#059669 100%);}.toast-error{background:linear-gradient(135deg,#ef4444 0%,#dc2626 100%);}.toast-info{background:linear-gradient(135deg,#3b82f6 0%,#2563eb 100%);}.dark .glass{background:rgba(255,255,255,0.05);border:1px solid rgba(255,255,255,0.1);}.dark .glass-dark{background:rgba(0,0,0,0.5);border:1px solid rgba(255,255,255,0.05);}.dark .sidebar{background:rgba(0,0,0,0.6);}.dark .main-content{background:rgba(0,0,0,0.3);}.dark body{background:linear-gradient(135deg,#1e293b 0%,#334155 25%,#475569 50%,#64748b 75%,#1e293b 100%);}@media (max-width:640px){.grid-responsive{grid-template-columns:1fr !important;}}@media (min-width:641px) and (max-width:768px){.grid-responsive{grid-template-columns:repeat(2,1fr) !important;}}@media (min-width:769px) and (max-width:1024px){.grid-responsive{grid-template-columns:repeat(3,1fr) !important;}}@media (min-width:1025px){.grid-responsive{grid-template-columns:repeat(4,1fr) !important;}}.mobile-sidebar{transform:translateX(-100%);transition:transform 0.3s ease;}.mobile-sidebar.open{transform:translateX(0);}.empty-state-illustration{width:200px;height:200px;margin:0 auto 2rem;position:relative;}.empty-state-illustration::before{content:'';position:absolute;top:50%;left:50%;transform:translate(-50%,-50%);width:100%;height:100%;background:radial-gradient(circle,rgba(59,130,246,0.1) 0%,transparent 70%);border-radius:50%;animation:pulse 3s ease-in-out infinite;}</style>
</head><body class="min-h-screen text-white font-sans"><div class="flex h-screen"><button id="mobileMenuToggle" class="lg:hidden fixed top-4 left-4 z-50 p-3 rounded-lg glass hover:bg-white/20 transition-colors"><i data-lucide="menu" class="w-6 h-6"></i></button><aside class="sidebar w-64 p-6 border-r border-white/10 fixed lg:relative lg:translate-x-0 mobile-sidebar z-40 h-full"><div class="mb-8"><div class="flex items-center justify-between mb-4"><h1 class="text-2xl font-bold bg-gradient-to-r from-blue-400 to-purple-400 bg-clip-text text-transparent"> ESP32 NAS </h1><button id="darkModeToggle" class="p-2 rounded-lg glass hover:bg-white/20 transition-colors"><i data-lucide="sun" class="w-5 h-5 dark:hidden"></i><i data-lucide="moon" class="w-5 h-5 hidden dark:block"></i></button></div><p class="text-gray-300 text-sm mt-1">Network Attached Storage</p></div><nav class="space-y-2"><div class="nav-item p-3 rounded-lg cursor-pointer flex items-center space-x-3" onclick="showSection('dashboard')"><svg class="w-5 h-5" fill="none" stroke="currentColor" viewBox="0 0 24 24"><path stroke-linecap="round" stroke-linejoin="round" stroke-width="2" d="M3 12l2-2m0 0l7-7 7 7M5 10v10a1 1 0 001 1h3m10-11l2 2m-2-2v10a1 1 0 01-1 1h-3m-6 0a1 1 0 001-1v-4a1 1 0 011-1h2a1 1 0 011 1v4a1 1 0 001 1m-6 0h6"></path></svg><span>Dashboard</span></div><div class="nav-item p-3 rounded-lg cursor-pointer flex items-center space-x-3" onclick="showSection('files')"><svg class="w-5 h-5" fill="none" stroke="currentColor" viewBox="0 0 24 24"><path stroke-linecap="round" stroke-linejoin="round" stroke-width="2" d="M3 7v10a2 2 0 002 2h14a2 2 0 002-2V9a2 2 0 00-2-2h-6l-2-2H5a2 2 0 00-2 2z"></path></svg><span>Files</span></div><div class="nav-item p-3 rounded-lg cursor-pointer flex items-center space-x-3" onclick="showSection('upload')"><svg class="w-5 h-5" fill="none" stroke="currentColor" viewBox="0 0 24 24"><path stroke-linecap="round" stroke-linejoin="round" stroke-width="2" d="M7 16a4 4 0 01-.88-7.903A5 5 0 1115.9 6L16 6a5 5 0 011 9.9M15 13l-3-3m0 0l-3 3m3-3v12"></path></svg><span>Upload</span></div><div class="nav-item p-3 rounded-lg cursor-pointer flex items-center space-x-3" onclick="loadFiles()"><svg class="w-5 h-5" fill="none" stroke="currentColor" viewBox="0 0 24 24"><path stroke-linecap="round" stroke-linejoin="round" stroke-width="2" d="M4 4v5h.582m15.356 2A8.001 8.001 0 004.582 9m0 0H9m11 11v-5h-.581m0 0a8.003 8.003 0 01-15.357-2m15.357 2H15"></path></svg><span>Refresh</span></div></nav><div class="mt-auto pt-8"><div class="glass rounded-lg p-4"><div class="flex items-center space-x-2 mb-2"><div class="w-2 h-2 bg-green-400 rounded-full animate-pulse"></div><span class="text-sm">System Status</span></div><div id="sidebar-status" class="text-xs text-gray-300"> Initializing... </div></div></div></aside><main class="main-content flex-1 overflow-hidden"><div class="h-full p-6 overflow-y-auto"><div class="glass rounded-2xl p-6 mb-6"><h2 class="text-xl font-semibold mb-4">Storage Statistics</h2><div class="grid grid-cols-1 md:grid-cols-4 gap-4"><div class="glass-dark rounded-xl p-4"><div class="text-3xl font-bold text-blue-400" id="total-storage">--</div><div class="text-sm text-gray-300 mt-1">Total Storage</div></div><div class="glass-dark rounded-xl p-4"><div class="text-3xl font-bold text-green-400" id="used-storage">--</div><div class="text-sm text-gray-300 mt-1">Used Space</div></div><div class="glass-dark rounded-xl p-4"><div class="text-3xl font-bold text-purple-400" id="free-storage">--</div><div class="text-sm text-gray-300 mt-1">Free Space</div></div><div class="glass-dark rounded-xl p-4"><div class="text-3xl font-bold text-orange-400" id="file-count">--</div><div class="text-sm text-gray-300 mt-1">Total Files</div></div></div><div class="mt-4"><div class="flex justify-between text-sm mb-2"><span>Storage Usage</span><span id="storage-percent">--%</span></div><div class="w-full bg-white/10 rounded-full h-2"><div id="storage-bar" class="bg-gradient-to-r from-blue-500 to-purple-500 h-2 rounded-full transition-all duration-500" style="width: 0%"></div></div></div></div><div class="glass rounded-2xl p-6 mb-6"><h3 class="text-lg font-semibold mb-4">Upload Files</h3><div class="upload-area glass-dark rounded-xl p-8 text-center cursor-pointer border-2 border-dashed border-white/20" id="uploadArea" onclick="document.getElementById('fileInput').click()"><svg class="w-16 h-16 mx-auto mb-4 text-gray-400" fill="none" stroke="currentColor" viewBox="0 0 24 24"><path stroke-linecap="round" stroke-linejoin="round" stroke-width="2" d="M7 16a4 4 0 01-.88-7.903A5 5 0 1115.9 6L16 6a5 5 0 011 9.9M15 13l-3-3m0 0l-3 3m3-3v12"></path></svg><p class="text-gray-300 mb-2">Click to select files or drag and drop</p><p class="text-xs text-gray-400">Multiple files supported</p><input type="file" id="fileInput" class="hidden" multiple onchange="handleFileSelect(this.files)"></div><div class="mt-4 hidden" id="progressContainer"><div class="flex justify-between text-sm mb-2"><span id="upload-filename">--</span><span id="upload-progress">0%</span></div><div class="w-full bg-white/10 rounded-full h-2"><div id="progress-fill" class="bg-gradient-to-r from-green-500 to-blue-500 h-2 rounded-full progress-fill" style="width: 0%"></div></div></div></div><div class="glass rounded-2xl p-6"><div class="flex justify-between items-center mb-6"><h3 class="text-lg font-semibold">Files</h3><div class="flex space-x-2"><button onclick="setViewMode('grid')" id="gridViewBtn" class="p-2 rounded-lg glass hover:bg-white/20"><svg class="w-5 h-5" fill="none" stroke="currentColor" viewBox="0 0 24 24"><path stroke-linecap="round" stroke-linejoin="round" stroke-width="2" d="M4 6a2 2 0 012-2h2a2 2 0 012 2v2a2 2 0 01-2 2H6a2 2 0 01-2-2V6zM14 6a2 2 0 012-2h2a2 2 0 012 2v2a2 2 0 01-2 2h-2a2 2 0 01-2-2V6zM4 16a2 2 0 012-2h2a2 2 0 012 2v2a2 2 0 01-2 2H6a2 2 0 01-2-2v-2zM14 16a2 2 0 012-2h2a2 2 0 012 2v2a2 2 0 01-2 2h-2a2 2 0 01-2-2v-2z"></path></svg></button><button onclick="setViewMode('list')" id="listViewBtn" class="p-2 rounded-lg glass hover:bg-white/20"><svg class="w-5 h-5" fill="none" stroke="currentColor" viewBox="0 0 24 24"><path stroke-linecap="round" stroke-linejoin="round" stroke-width="2" d="M4 6h16M4 10h16M4 14h16M4 18h16"></path></svg></button></div></div><div id="files-container" class="grid grid-responsive gap-4"><div class="col-span-full text-center py-12 text-gray-400"><svg class="w-16 h-16 mx-auto mb-4" fill="none" stroke="currentColor" viewBox="0 0 24 24"><path stroke-linecap="round" stroke-linejoin="round" stroke-width="2" d="M9 13h6m-3-3v6m5 5H7a2 2 0 01-2-2V5a2 2 0 012-2h5.586a1 1 0 01.707.293l5.414 5.414a1 1 0 01.293.707V19a2 2 0 01-2 2z"></path></svg><p>Loading files...</p></div></div></div></div></main></div><div id="toast-container"></div> <script>
let currentViewMode = 'grid';
async function loadFiles() {
const container = document.getElementById('files-container');
container.innerHTML = `
<div class="col-span-full text-center py-12 text-gray-400">
<svg class="w-16 h-16 mx-auto mb-4 animate-spin" fill="none" stroke="currentColor" viewBox="0 0 24 24">
<path stroke-linecap="round" stroke-linejoin="round" stroke-width="2" d="M4 4v5h.582m15.356 2A8.001 8.001 0 004.582 9m0 0H9m11 11v-5h-.581m0 0a8.003 8.003 0 01-15.357-2m15.357 2H15"></path>
</svg>
<p>Loading files...</p>
</div>
`;
try {
const response = await fetch('/list');
if (!response.ok) throw new Error('Failed to load files');
const data = await response.json();
if (data.error) {
container.innerHTML = `<div class="col-span-full text-center py-12 text-red-400"><p>${data.error}</p></div>`;
return;
}
if (!data.files || data.files.length === 0) {
container.innerHTML = `
<div class="col-span-full text-center py-12">
<div class="empty-state-illustration">
<div class="flex items-center justify-center h-full">
<div class="relative">
<div class="w-32 h-32 rounded-full bg-gradient-to-br from-blue-500/20 to-purple-500/20 flex items-center justify-center">
<i data-lucide="hard-drive" class="w-16 h-16 text-blue-400"></i>
</div>
<div class="absolute -top-2 -right-2 w-8 h-8 rounded-full bg-gradient-to-br from-green-500 to-green-400 flex items-center justify-center">
<i data-lucide="plus" class="w-4 h-4 text-white"></i>
</div>
</div>
</div>
</div>
<h3 class="text-xl font-semibold text-gray-300 mb-2">No files yet</h3>
<p class="text-gray-400 mb-6 max-w-md mx-auto">
Your SD card is empty. Start by uploading some files to get started with your ESP32 NAS.
</p>
<button onclick="document.getElementById('fileInput').click()"
class="inline-flex items-center space-x-2 px-6 py-3 bg-gradient-to-r from-blue-500 to-purple-500 rounded-lg hover:from-blue-600 hover:to-purple-600 transition-all transform hover:scale-105">
<i data-lucide="upload" class="w-5 h-5"></i>
<span>Upload Your First File</span>
</button>
</div>
`;
document.getElementById('file-count').textContent = '0';
lucide.createIcons();
return;
}
renderFiles(data.files);
document.getElementById('file-count').textContent = data.files.length;
lucide.createIcons();
} catch (error) {
container.innerHTML = `<div class="col-span-full text-center py-12 text-red-400"><p>Failed to load files: ${error.message}</p></div>`;
}
}
function renderFiles(files) {
const container = document.getElementById('files-container');
if (currentViewMode === 'grid') {
container.className = 'grid grid-responsive gap-4';
container.innerHTML = files.map(file => `
<div class="file-card glass-dark rounded-xl p-4 cursor-pointer group">
<div class="flex items-center justify-between mb-3">
<div class="w-12 h-12 rounded-lg bg-gradient-to-br from-blue-500 to-purple-500 flex items-center justify-center">
<i data-lucide="${getFileIcon(file.name)}" class="w-6 h-6 text-white"></i>
</div>
<div class="opacity-0 group-hover:opacity-100 transition-opacity">
<button onclick="deleteFile('${file.name}')" class="p-1 rounded hover:bg-red-500/20 text-red-400">
<i data-lucide="trash-2" class="w-4 h-4"></i>
</button>
</div>
</div>
<div class="mb-2">
<div class="font-medium text-sm truncate" title="${file.name}">${file.name}</div>
</div>
<div class="flex items-center justify-between">
<span class="text-xs text-gray-400">${formatSize(file.size)}</span>
<a href="/download?file=${encodeURIComponent(file.name)}" class="text-blue-400 hover:text-blue-300">
<i data-lucide="download" class="w-4 h-4"></i>
</a>
</div>
</div>
`).join('');
} else {
container.className = 'space-y-2';
container.innerHTML = files.map(file => `
<div class="glass-dark rounded-xl p-4 flex items-center justify-between group hover:bg-white/5 transition-all">
<div class="flex items-center space-x-3">
<div class="w-10 h-10 rounded-lg bg-gradient-to-br from-blue-500 to-purple-500 flex items-center justify-center">
<i data-lucide="${getFileIcon(file.name)}" class="w-5 h-5 text-white"></i>
</div>
<div>
<div class="font-medium">${file.name}</div>
<div class="text-sm text-gray-400">${formatSize(file.size)}</div>
</div>
</div>
<div class="flex items-center space-x-2 opacity-0 group-hover:opacity-100 transition-opacity">
<a href="/download?file=${encodeURIComponent(file.name)}" class="p-2 rounded-lg hover:bg-blue-500/20 text-blue-400">
<i data-lucide="download" class="w-4 h-4"></i>
</a>
<button onclick="deleteFile('${file.name}')" class="p-2 rounded-lg hover:bg-red-500/20 text-red-400">
<i data-lucide="trash-2" class="w-4 h-4"></i>
</button>
</div>
</div>
`).join('');
}
}
function setViewMode(mode) {
currentViewMode = mode;
const gridBtn = document.getElementById('gridViewBtn');
const listBtn = document.getElementById('listViewBtn');
if (mode === 'grid') {
gridBtn.classList.add('bg-white/20');
listBtn.classList.remove('bg-white/20');
} else {
listBtn.classList.add('bg-white/20');
gridBtn.classList.remove('bg-white/20');
}
loadFiles();
}
async function loadStatus() {
try {
const response = await fetch('/status');
if (!response.ok) return;
const data = await response.json();
if (data.sd_available) {
const totalMB = Math.round(data.sd_size_mb);
const usedMB = Math.round(data.sd_used_mb);
const freeMB = Math.round(data.sd_free_mb);
const percent = Math.round((usedMB / totalMB) * 100);
document.getElementById('total-storage').textContent = `${totalMB} MB`;
document.getElementById('used-storage').textContent = `${usedMB} MB`;
document.getElementById('free-storage').textContent = `${freeMB} MB`;
document.getElementById('storage-percent').textContent = `${percent}%`;
document.getElementById('storage-bar').style.width = `${percent}%`;
} else {
document.getElementById('total-storage').textContent = '--';
document.getElementById('used-storage').textContent = '--';
document.getElementById('free-storage').textContent = '--';
document.getElementById('storage-percent').textContent = '--';
document.getElementById('storage-bar').style.width = '0%';
}
const statusText = data.wifi_connected ? 'Connected' : 'Disconnected';
const sdStatus = data.sd_available ? 'SD Ready' : 'No SD Card';
document.getElementById('sidebar-status').textContent = `Wi-Fi: ${statusText} | ${sdStatus}`;
} catch (error) {
console.error('Failed to load status:', error);
}
}
function formatSize(bytes) {
if (bytes === 0) return '0 B';
const k = 1024;
const sizes = ['B', 'KB', 'MB', 'GB'];
const i = Math.floor(Math.log(bytes) / Math.log(k));
return parseFloat((bytes / Math.pow(k, i)).toFixed(1)) + ' ' + sizes[i];
}
function handleFileSelect(files) {
for (let file of files) {
uploadFile(file);
}
}
async function uploadFile(file) {
const progressContainer = document.getElementById('progressContainer');
const progressFill = document.getElementById('progress-fill');
const uploadProgress = document.getElementById('upload-progress');
const uploadFilename = document.getElementById('upload-filename');
const uploadArea = document.getElementById('uploadArea');
progressContainer.classList.remove('hidden');
uploadFilename.textContent = file.name;
uploadArea.style.pointerEvents = 'none';
uploadArea.classList.add('pulse-animation');
try {
const xhr = new XMLHttpRequest();
xhr.upload.addEventListener('progress', function (e) {
if (e.lengthComputable) {
const percentComplete = Math.round((e.loaded / e.total) * 100);
progressFill.style.width = percentComplete + '%';
uploadProgress.textContent = percentComplete + '%';
}
});
xhr.addEventListener('load', function () {
if (xhr.status === 200) {
progressFill.style.width = '100%';
uploadProgress.textContent = '100%';
setTimeout(() => {
progressContainer.classList.add('hidden');
progressFill.style.width = '0%';
uploadProgress.textContent = '0%';
uploadArea.style.pointerEvents = 'auto';
uploadArea.classList.remove('pulse-animation');
loadFiles();
showToast(`File "${file.name}" uploaded successfully`, 'success');
}, 1000);
} else {
throw new Error('Upload failed');
}
});
xhr.addEventListener('error', function () {
throw new Error('Upload failed');
});
xhr.open('POST', '/upload');
xhr.send(file);
} catch (error) {
progressContainer.classList.add('hidden');
progressFill.style.width = '0%';
uploadProgress.textContent = '0%';
uploadArea.style.pointerEvents = 'auto';
uploadArea.classList.remove('pulse-animation');
showToast('Upload failed: ' + error.message, 'error');
}
}
async function deleteFile(filename) {
if (!confirm(`Are you sure you want to delete "${filename}"?`)) {
return;
}
try {
const response = await fetch(`/delete?file=${encodeURIComponent(filename)}`, {
method: 'DELETE'
});
if (!response.ok) {
throw new Error('Failed to delete file');
}
loadFiles();
loadStatus();
showToast(`File "${filename}" deleted successfully`, 'success');
} catch (error) {
showToast('Delete failed: ' + error.message, 'error');
}
}
function showSection(section) {
console.log('Showing section:', section);
}
const uploadArea = document.getElementById('uploadArea');
uploadArea.addEventListener('dragover', function (e) {
e.preventDefault();
uploadArea.classList.add('dragover');
});
uploadArea.addEventListener('dragleave', function (e) {
e.preventDefault();
uploadArea.classList.remove('dragover');
});
uploadArea.addEventListener('drop', function (e) {
e.preventDefault();
uploadArea.classList.remove('dragover');
const files = e.dataTransfer.files;
handleFileSelect(files);
});
function getFileIcon(filename) {
const extension = filename.split('.').pop().toLowerCase();
const iconMap = {
'jpg': 'image', 'jpeg': 'image', 'png': 'image', 'gif': 'image', 'svg': 'image', 'webp': 'image', 'ico': 'image',
'pdf': 'file-text', 'doc': 'file-text', 'docx': 'file-text', 'txt': 'file-text', 'rtf': 'file-text',
'xls': 'file-spreadsheet', 'xlsx': 'file-spreadsheet', 'csv': 'file-spreadsheet',
'ppt': 'file-presentation', 'pptx': 'file-presentation',
'mp3': 'music', 'wav': 'music', 'flac': 'music', 'aac': 'music', 'ogg': 'music', 'm4a': 'music',
'mp4': 'video', 'avi': 'video', 'mkv': 'video', 'mov': 'video', 'wmv': 'video', 'flv': 'video',
'zip': 'archive', 'rar': 'archive', '7z': 'archive', 'tar': 'archive', 'gz': 'archive',
'js': 'code', 'html': 'code', 'css': 'code', 'py': 'code', 'cpp': 'code', 'c': 'code', 'java': 'code',
'php': 'code', 'rb': 'code', 'go': 'code', 'rs': 'code', 'swift': 'code', 'kt': 'code',
'default': 'file'
};
return iconMap[extension] || iconMap['default'];
}
function showToast(message, type = 'info', duration = 3000) {
const toastContainer = document.getElementById('toast-container');
const toast = document.createElement('div');
toast.className = `toast glass rounded-xl p-4 flex items-center space-x-3 min-w-[300px] toast-${type}`;
const iconMap = {
'success': 'check-circle',
'error': 'x-circle',
'info': 'info'
};
toast.innerHTML = `
<div class="flex-shrink-0">
<i data-lucide="${iconMap[type]}" class="w-5 h-5"></i>
</div>
<div class="flex-1">
<p class="text-sm font-medium">${message}</p>
</div>
<button onclick="this.parentElement.remove()" class="flex-shrink-0 p-1 rounded hover:bg-white/20">
<i data-lucide="x" class="w-4 h-4"></i>
</button>
`;
toastContainer.appendChild(toast);
lucide.createIcons();
setTimeout(() => toast.classList.add('show'), 100);
setTimeout(() => {
toast.classList.remove('show');
setTimeout(() => toast.remove(), 300);
}, duration);
}
function toggleDarkMode() {
const html = document.documentElement;
const isDark = html.classList.contains('dark');
if (isDark) {
html.classList.remove('dark');
localStorage.setItem('darkMode', 'false');
} else {
html.classList.add('dark');
localStorage.setItem('darkMode', 'true');
}
lucide.createIcons();
}
function toggleMobileMenu() {
const sidebar = document.querySelector('.mobile-sidebar');
sidebar.classList.toggle('open');
}
document.addEventListener('click', function (e) {
const sidebar = document.querySelector('.mobile-sidebar');
const menuToggle = document.getElementById('mobileMenuToggle');
if (window.innerWidth < 1024 &&
!sidebar.contains(e.target) &&
!menuToggle.contains(e.target) &&
sidebar.classList.contains('open')) {
sidebar.classList.remove('open');
}
});
document.addEventListener('DOMContentLoaded', function () {
const savedDarkMode = localStorage.getItem('darkMode');
if (savedDarkMode === 'true') {
document.documentElement.classList.add('dark');
}
document.getElementById('darkModeToggle').addEventListener('click', toggleDarkMode);
document.getElementById('mobileMenuToggle').addEventListener('click', toggleMobileMenu);
setViewMode('grid');
loadFiles();
loadStatus();
setInterval(loadStatus, 30000);
lucide.createIcons();
});
</script>
</body></html>)rawliteral";

// Function to initialize SD card
bool initSDCard() {
  Serial.println("Initializing SD card...");
  
  if (!SD.begin(SD_CS_PIN)) {
    Serial.println("ERROR: SD card initialization failed!");
    return false;
  }
  
  Serial.println("SD card initialized successfully.");
  
  uint8_t cardType = SD.cardType();
  if (cardType == CARD_NONE) {
    Serial.println("No SD card attached");
    return false;
  }
  
  Serial.print("SD Card Type: ");
  if (cardType == CARD_MMC) {
    Serial.println("MMC");
  } else if (cardType == CARD_SD) {
    Serial.println("SDSC");
  } else if (cardType == CARD_SDHC) {
    Serial.println("SDHC");
  } else {
    Serial.println("UNKNOWN");
  }
  
  uint64_t cardSize = SD.cardSize() / (1024 * 1024);
  Serial.printf("SD Card Size: %lluMB\n", cardSize);
  
  return true;
}

// Function to connect to Wi-Fi
bool connectToWiFi() {
  Serial.println("Connecting to Wi-Fi...");
  
  WiFi.begin(ssid, password);
  
  int attempts = 0;
  while (WiFi.status() != WL_CONNECTED && attempts < 20) {
    delay(500);
    Serial.print(".");
    attempts++;
  }
  
  if (WiFi.status() == WL_CONNECTED) {
    Serial.println("\nWi-Fi connected successfully!");
    Serial.print("IP address: ");
    Serial.println(WiFi.localIP());
    return true;
  } else {
    Serial.println("\nFailed to connect to Wi-Fi!");
    return false;
  }
}

// Function to list files on SD card as JSON
String listFilesAsJSON() {
  DynamicJsonDocument doc(4096);
  JsonArray files = doc.createNestedArray("files");
  
  File root = SD.open("/");
  if (!root || !root.isDirectory()) {
    Serial.println("Failed to open directory");
    doc["error"] = "Failed to open SD card directory";
    return "";
  }
  
  File file = root.openNextFile();
  while (file) {
    if (!file.isDirectory()) {
      JsonObject fileObj = files.createNestedObject();
      fileObj["name"] = String(file.name());
      fileObj["size"] = file.size();
      fileObj["path"] = String(file.path());
    }
    file = root.openNextFile();
  }
  
  String jsonString;
  serializeJson(doc, jsonString);
  return jsonString;
}

// Function to get MIME type based on file extension
String getMimeType(String filename) {
  if (filename.endsWith(".html")) return "text/html";
  if (filename.endsWith(".css")) return "text/css";
  if (filename.endsWith(".js")) return "application/javascript";
  if (filename.endsWith(".json")) return "application/json";
  if (filename.endsWith(".png")) return "image/png";
  if (filename.endsWith(".jpg") || filename.endsWith(".jpeg")) return "image/jpeg";
  if (filename.endsWith(".gif")) return "image/gif";
  if (filename.endsWith(".txt")) return "text/plain";
  if (filename.endsWith(".pdf")) return "application/pdf";
  if (filename.endsWith(".zip")) return "application/zip";
  return "application/octet-stream";
}

void setup() {
  Serial.begin(115200);
  delay(1000);
  
  Serial.println("ESP32 SD Card Web Server Starting...");
  
  // Initialize SD card
  if (!initSDCard()) {
    Serial.println("SD card initialization failed. Continuing without SD functionality.");
  }
  
  // Connect to Wi-Fi
  if (!connectToWiFi()) {
    Serial.println("Wi-Fi connection failed. Restarting...");
    ESP.restart();
  }
  
  // Setup web server routes
  server.on("/", HTTP_GET, [](AsyncWebServerRequest *request){
    request->send(200, "text/html", index_html);
  });
  
  server.on("/list", HTTP_GET, [](AsyncWebServerRequest *request){
    if (!SD.cardType()) {
      request->send(500, "application/json", "{\"error\":\"SD card not available\"}");
      return;
    }
    
    String json = listFilesAsJSON();
    if (json.isEmpty()) {
      request->send(500, "application/json", "{\"error\":\"Failed to read files\"}");
    } else {
      request->send(200, "application/json", json);
    }
  });
  
  server.on("/status", HTTP_GET, [](AsyncWebServerRequest *request){
    DynamicJsonDocument doc(1024);
    
    doc["wifi_connected"] = (WiFi.status() == WL_CONNECTED);
    doc["wifi_ssid"] = ssid;
    doc["ip_address"] = WiFi.localIP().toString();
    doc["sd_available"] = (SD.cardType() != CARD_NONE);
    
    if (SD.cardType() != CARD_NONE) {
      doc["sd_size_mb"] = SD.cardSize() / (1024 * 1024);
      doc["sd_used_mb"] = SD.usedBytes() / (1024 * 1024);
      doc["sd_free_mb"] = (SD.cardSize() - SD.usedBytes()) / (1024 * 1024);
    }
    
    doc["uptime_ms"] = millis();
    doc["free_heap"] = ESP.getFreeHeap();
    
    String jsonString;
    serializeJson(doc, jsonString);
    request->send(200, "application/json", jsonString);
  });
  
  // Download route
  server.on("/download", HTTP_GET, [](AsyncWebServerRequest *request){
    if (!SD.cardType()) {
      request->send(500, "text/plain", "SD card not available");
      return;
    }
    
    if (!request->hasParam("file")) {
      request->send(400, "text/plain", "Missing file parameter");
      return;
    }
    
    String filename = request->getParam("file")->value();
    
    // Security check: prevent directory traversal
    if (filename.indexOf("/") != -1 || filename.indexOf("\\") != -1 || filename.indexOf("..") != -1) {
      request->send(400, "text/plain", "Invalid filename");
      return;
    }
    
    if (!SD.exists(filename)) {
      request->send(404, "text/plain", "File not found");
      return;
    }
    
    File file = SD.open(filename, FILE_READ);
    if (!file) {
      request->send(500, "text/plain", "Failed to open file");
      return;
    }
    
    String contentType = getMimeType(filename);
    
    // Send file with proper headers
    request->send(file, contentType, filename);
  });
  
  // Upload handler
  server.on("/upload", HTTP_POST, [](AsyncWebServerRequest *request){
    request->send(200, "text/plain", "Upload complete");
  }, [](AsyncWebServerRequest *request, const String& filename, size_t index, uint8_t *data, size_t len, bool final){
    if (!SD.cardType()) {
      request->send(500, "text/plain", "SD card not available");
      return;
    }
    
    // Security check: prevent directory traversal
    if (filename.indexOf("/") != -1 || filename.indexOf("\\") != -1 || filename.indexOf("..") != -1) {
      request->send(400, "text/plain", "Invalid filename");
      return;
    }
    
    File file;
    if (index == 0) {
      // New upload, create file
      file = SD.open(filename, FILE_WRITE);
      if (!file) {
        Serial.println("Failed to create file for upload");
        return;
      }
      Serial.printf("Upload started: %s\n", filename.c_str());
    } else {
      // Continue upload, append to existing file
      file = SD.open(filename, FILE_APPEND);
      if (!file) {
        Serial.println("Failed to open file for append");
        return;
      }
    }
    
    if (file.write(data, len) != len) {
      Serial.println("Write failed");
    }
    
    file.close();
    
    if (final) {
      Serial.printf("Upload complete: %s (%u bytes)\n", filename.c_str(), index + len);
    }
  });
  
  // Delete handler
  server.on("/delete", HTTP_DELETE, [](AsyncWebServerRequest *request){
    if (!SD.cardType()) {
      request->send(500, "text/plain", "SD card not available");
      return;
    }
    
    if (!request->hasParam("file")) {
      request->send(400, "text/plain", "Missing file parameter");
      return;
    }
    
    String filename = request->getParam("file")->value();
    
    // Security check: prevent directory traversal
    if (filename.indexOf("/") != -1 || filename.indexOf("\\") != -1 || filename.indexOf("..") != -1) {
      request->send(400, "text/plain", "Invalid filename");
      return;
    }
    
    if (!SD.exists(filename)) {
      request->send(404, "text/plain", "File not found");
      return;
    }
    
    if (SD.remove(filename)) {
      Serial.printf("File deleted: %s\n", filename.c_str());
      request->send(200, "text/plain", "File deleted successfully");
    } else {
      request->send(500, "text/plain", "Failed to delete file");
    }
  });
  
  // Start server
  server.begin();
  Serial.println("HTTP server started");
  Serial.println("Access the web server at: http://" + WiFi.localIP().toString());
}

void loop() {
  // Handle any periodic tasks here
  delay(1000);
  
  // Check Wi-Fi connection status
  static unsigned long lastWifiCheck = 0;
  if (millis() - lastWifiCheck > 30000) {  // Check every 30 seconds
    lastWifiCheck = millis();
    if (WiFi.status() != WL_CONNECTED) {
      Serial.println("Wi-Fi disconnected! Attempting to reconnect...");
      connectToWiFi();
    }
  }
}
