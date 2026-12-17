# Workspace Memory
This file is maintained automatically by Code Janitor so Claude, Codex, Bob, and any other AI agent can reuse repo context without rescanning everything from scratch.
Generated: 2026-12-17T14:22:54.028Z
Workspace: Mine Safety Project
Workspace root: d:\Engineering Projects\Mine Safety Project\Mine Safety Project
Refresh reason: tracked-change
Output path: graphify-out/WORKSPACE_MEMORY.md
Shared mirror: workspacememory.md
Structured manifest: workspace.json
## Handoff Guidance
- Read `graphify-out/GRAPH_REPORT.md` first when the request is about architecture, dependencies, file ownership, or codebase navigation.
- Use this memory file and the workspace-root `workspacememory.md` mirror for recent activity, hot files, Git-aware status, and GitHub-enriched project context.
- Use the workspace-root `workspace.json` file when an AI agent wants machine-readable repo metadata, file inventory, package details, and Git/Graphify summaries without rescanning the repository.
- Refresh this file with the `Code Janitor: Refresh Workspace Memory` command after significant edits or branch changes.
## Repository Blueprint
- Audience: any AI agent working in this repository can treat this file as the current handoff ledger.
- Graphify report: not available yet
- Graphify graph: not available yet
- Last activity: 2026-12-17T14:22:51.971Z
## Workspace Focus
- Active file in focus: .gitignore
- Hottest files right now: esp32/MineSafety/secrets.h (9), config.json (6), .gitignore (2), config.example.json (2)
- Suggested starting points: .gitignore, esp32/MineSafety/secrets.h, config.json, config.example.json, firebase_rules.json, app.py
## Current Workspace
- Active file: .gitignore
- Tracked files in snapshot: 5112
- Top-level areas: venv (5093), [root] (13), esp32 (3), static (2), templates (1)
- Primary file types: .py (3301), .pyi (283), .pyd (200), [no extension] (116), .mat (110), .a (109), .gz (97), .lib (90)
- Key files: .gitignore, README.md, venv/Lib/site-packages/flask/sansio/README.md, venv/Lib/site-packages/sklearn/externals/array_api_compat/README.md, venv/Lib/site-packages/sklearn/externals/array_api_extra/README.md
## Package Snapshot
- Package metadata unavailable: package.json was not found.
## Current Stack
- Logged change events: 23
- Change mix: save (21), delete (1), rename (1)
- Remembered file snapshots: 6
- Working tree summary: fatal: not a git repository (or any of the parent directories): .git
## Tracked Snapshots
- .gitignore | 6 lines | 75 chars | hash 6d6603c385ba
  Last snapshot: 2026-12-17T14:22:51.971Z
  Preview: "venv/ / # config.json / # esp32/MineSafety/secrets.h / readings.csv / __pycache__/"
- app.py | 560 lines | 12808 chars | hash 21342e55a1b2
  Last snapshot: 2026-12-17T14:02:59.756Z
  Preview: "import csv / import json / import time / import threading / import subprocess / import sys / import math / from pathlib import Path / from datetime import datetime / import requests / import joblib / from flask import..."
- firebase_rules.json | 13 lines | 267 chars | hash b5a1f7a98975
  Last snapshot: 2026-12-17T14:00:29.630Z
  Preview: "{ / "rules": { / ".read": false, / ".write": false, / "workers": { / "$uid": { / ".read": "auth != null && auth.uid == 'nwUYYtZcLJOAg2qXKuyvX3t3jvq2'", / ".write": "auth != null && auth.uid == 'nwUYYtZcLJOAg2qXKuyvX3t..."
- config.json | 9 lines | 300 chars | hash 7cd11f7cc62b
  Last snapshot: 2026-12-17T13:53:33.890Z
  Preview: "{ / "api_key": "AIzaSyAabtFwkerIlC0kL3PKbGCfpkTuMmPWhTc", / "database_url": "https://mine-33a06-default-rtdb.firebaseio.com", / "email": "muvvalapraneeth@gmail.com", / "password": "AKTM@2231", / "telegram_token": "918..."
- esp32/MineSafety/secrets.h | 7 lines | 283 chars | hash 14fbf22c59ff
  Last snapshot: 2026-12-17T13:50:15.123Z
  Preview: "#define WIFI_SSID "OnePlus Nord CE 2 Lite 5G" / #define WIFI_PASSWORD "AKTM@2231" / #define API_KEY "AIzaSyAabtFwkerIlC0kL3PKbGCfpkTuMmPWhTc" / #define DB_URL "https://mine-33a06-default-rtdb.firebaseio.com" / #define..."
- esp32/MineSafety/MineSafety.ino | 175 lines | 5211 chars | hash 7c0188e9932a
  Last snapshot: 2026-12-17T13:49:15.139Z
  Preview: "#include <WiFi.h> / #include <WiFiClientSecure.h> / #include <HTTPClient.h> / #include <ArduinoJson.h> / #include <Wire.h> / #include <math.h> / #include <time.h> / #include "secrets.h" / #include "firebase_certs.h" /..."

## Recent Changes
### 2026-12-17T14:22:51.971Z | saved | .gitignore
- Summary: Line 3: inserted 1 line.
- Before: 6 lines | 73 chars | hash bad1c9d84fbf | preview: "venv/ / # config.json / esp32/MineSafety/secrets.h / readings.csv / __pycache__/"
- After: 6 lines | 75 chars | hash 6d6603c385ba | preview: "venv/ / # config.json / # esp32/MineSafety/secrets.h / readings.csv / __pycache__/"
- Current fragment: "#"

### 2026-12-17T14:22:48.871Z | saved | .gitignore
- Summary: Line 2: inserted 1 line.
- Before: 6 lines | 71 chars | hash ca16ac60023e | preview: "venv/ / config.json / esp32/MineSafety/secrets.h / readings.csv / __pycache__/"
- After: 6 lines | 73 chars | hash bad1c9d84fbf | preview: "venv/ / # config.json / esp32/MineSafety/secrets.h / readings.csv / __pycache__/"
- Current fragment: "#"

### 2026-12-17T14:02:59.756Z | saved | app.py
- Summary: Line 1: replaced 51 lines with 559 lines.
- Before: 52 lines | 3,500 chars | hash 91c76da270e5 | preview: "import csv,json,time,threading,subprocess,sys / from pathlib import Path / import requests,joblib / from flask import Flask,render_template,jsonify,send_file / B=Path(__file__).resolve().parent / cfg=json.loads((B/'co..."
- After: 560 lines | 12,808 chars | hash 21342e55a1b2 | preview: "import csv / import json / import time / import threading / import subprocess / import sys / import math / from pathlib import Path / from datetime import datetime / import requests / import joblib / from flask import..."
- Previous fragment: "import csv,json,time,threading,subprocess,sys / from pathlib import Path / import requests,joblib / from flask import Flask,render_template,jsonify,send_file / B=Path(__file__)...."
- Current fragment: "import csv / import json / import time / import threading / import subprocess / import sys / import math / from pathlib import Path / from datetime import datetime / import requ..."

### 2026-12-17T14:00:29.630Z | saved | firebase_rules.json
- Summary: Line 7: replaced 2 lines with 2 lines.
- Before: 13 lines | 215 chars | hash b75514e7223e | preview: "{ / "rules": { / ".read": false, / ".write": false, / "workers": { / "$uid": { / ".read": "auth != null && auth.uid == $uid", / ".write": "auth != null && auth.uid == $uid" / } / } / } / }"
- After: 13 lines | 267 chars | hash b5a1f7a98975 | preview: "{ / "rules": { / ".read": false, / ".write": false, / "workers": { / "$uid": { / ".read": "auth != null && auth.uid == 'nwUYYtZcLJOAg2qXKuyvX3t3jvq2'", / ".write": "auth != null && auth.uid == 'nwUYYtZcLJOAg2qXKuyvX3t..."
- Previous fragment: "$uid", / ".write": "auth != null && auth.uid == $uid"
- Current fragment: "'nwUYYtZcLJOAg2qXKuyvX3t3jvq2'", / ".write": "auth != null && auth.uid == 'nwUYYtZcLJOAg2qXKuyvX3t3jvq2'"

### 2026-12-17T14:00:19.867Z | saved | firebase_rules.json
- Summary: Line 1: replaced 1 line with 12 lines.
- Before: 2 lines | 149 chars | hash 300a28531194 | preview: "{"rules":{".read":false,".write":false,"workers":{"$uid":{".read":"auth != null && auth.uid == $uid",".write":"auth != null && auth.uid == $uid"}}}}"
- After: 13 lines | 215 chars | hash b75514e7223e | preview: "{ / "rules": { / ".read": false, / ".write": false, / "workers": { / "$uid": { / ".read": "auth != null && auth.uid == $uid", / ".write": "auth != null && auth.uid == $uid" / } / } / } / }"
- Previous fragment: ""rules":{".read":false,".write":false,"workers":{"$uid":{".read":"auth != null && auth.uid == $uid",".write":"auth != null && auth.uid == $uid"}}}"
- Current fragment: ""rules": { / ".read": false, / ".write": false, / "workers": { / "$uid": { / ".read": "auth != null && auth.uid == $uid", / ".write": "auth != null && auth.uid == $uid" / } / } / }"

### 2026-12-17T14:00:15.103Z | deleted | config.example.json
- Summary: Deleted file.
- Before: 9 lines | 244 chars | hash dfc7b6dd9d81 | preview: "{ / "api_key": "YOUR_FIREBASE_WEB_API_KEY", / "database_url": "https://YOUR_PROJECT-default-rtdb.firebaseio.com", / "email": "YOUR_FIREBASE_USER_EMAIL", / "password": "YOUR_FIREBASE_PASSWORD", / "telegram_token": "",..."

### 2026-12-17T13:53:33.890Z | saved | config.json
- Summary: Line 6: inserted 1 line.
- Before: 9 lines | 254 chars | hash d1e97be3bbf6 | preview: "{ / "api_key": "AIzaSyAabtFwkerIlC0kL3PKbGCfpkTuMmPWhTc", / "database_url": "https://mine-33a06-default-rtdb.firebaseio.com", / "email": "muvvalapraneeth@gmail.com", / "password": "AKTM@2231", / "telegram_token": "",..."
- After: 9 lines | 300 chars | hash 7cd11f7cc62b | preview: "{ / "api_key": "AIzaSyAabtFwkerIlC0kL3PKbGCfpkTuMmPWhTc", / "database_url": "https://mine-33a06-default-rtdb.firebaseio.com", / "email": "muvvalapraneeth@gmail.com", / "password": "AKTM@2231", / "telegram_token": "918..."
- Current fragment: "9187398551:AAEnEVqsT8ZSQGUgsdNhbD-UmRmaCEBkXzM"

### 2026-12-17T13:53:25.944Z | saved | config.json
- Summary: Line 7: inserted 1 line.
- Before: 9 lines | 244 chars | hash 2ed46cc10853 | preview: "{ / "api_key": "AIzaSyAabtFwkerIlC0kL3PKbGCfpkTuMmPWhTc", / "database_url": "https://mine-33a06-default-rtdb.firebaseio.com", / "email": "muvvalapraneeth@gmail.com", / "password": "AKTM@2231", / "telegram_token": "",..."
- After: 9 lines | 254 chars | hash d1e97be3bbf6 | preview: "{ / "api_key": "AIzaSyAabtFwkerIlC0kL3PKbGCfpkTuMmPWhTc", / "database_url": "https://mine-33a06-default-rtdb.firebaseio.com", / "email": "muvvalapraneeth@gmail.com", / "password": "AKTM@2231", / "telegram_token": "",..."
- Current fragment: "5894540112"

### 2026-12-17T13:51:23.075Z | saved | config.json
- Summary: Line 4: replaced 2 lines with 2 lines.
- Before: 9 lines | 256 chars | hash e4d65aa53b17 | preview: "{ / "api_key": "AIzaSyAabtFwkerIlC0kL3PKbGCfpkTuMmPWhTc", / "database_url": "https://mine-33a06-default-rtdb.firebaseio.com", / "email": "YOUR_FIREBASE_USER_EMAIL", / "password": "YOUR_FIREBASE_PASSWORD", / "telegram_..."
- After: 9 lines | 244 chars | hash 2ed46cc10853 | preview: "{ / "api_key": "AIzaSyAabtFwkerIlC0kL3PKbGCfpkTuMmPWhTc", / "database_url": "https://mine-33a06-default-rtdb.firebaseio.com", / "email": "muvvalapraneeth@gmail.com", / "password": "AKTM@2231", / "telegram_token": "",..."
- Previous fragment: "YOUR_FIREBASE_USER_EMAIL", / "password": "YOUR_FIREBASE_PASSWORD"
- Current fragment: "muvvalapraneeth@gmail.com", / "password": "AKTM@2231"

### 2026-12-17T13:51:15.323Z | saved | config.json
- Summary: Line 2: replaced 1 line with 1 line.
- Before: 9 lines | 242 chars | hash acd0a2b3ce74 | preview: "{ / "api_key": "YOUR_FIREBASE_WEB_API_KEY", / "database_url": "https://mine-33a06-default-rtdb.firebaseio.com", / "email": "YOUR_FIREBASE_USER_EMAIL", / "password": "YOUR_FIREBASE_PASSWORD", / "telegram_token": "", /..."
- After: 9 lines | 256 chars | hash e4d65aa53b17 | preview: "{ / "api_key": "AIzaSyAabtFwkerIlC0kL3PKbGCfpkTuMmPWhTc", / "database_url": "https://mine-33a06-default-rtdb.firebaseio.com", / "email": "YOUR_FIREBASE_USER_EMAIL", / "password": "YOUR_FIREBASE_PASSWORD", / "telegram_..."
- Previous fragment: "YOUR_FIREBASE_WEB_API_KEY"
- Current fragment: "AIzaSyAabtFwkerIlC0kL3PKbGCfpkTuMmPWhTc"

### 2026-12-17T13:51:04.960Z | saved | config.json
- Summary: Line 3: replaced 1 line with 1 line.
- Before: 9 lines | 244 chars | hash dfc7b6dd9d81 | preview: "{ / "api_key": "YOUR_FIREBASE_WEB_API_KEY", / "database_url": "https://YOUR_PROJECT-default-rtdb.firebaseio.com", / "email": "YOUR_FIREBASE_USER_EMAIL", / "password": "YOUR_FIREBASE_PASSWORD", / "telegram_token": "",..."
- After: 9 lines | 242 chars | hash acd0a2b3ce74 | preview: "{ / "api_key": "YOUR_FIREBASE_WEB_API_KEY", / "database_url": "https://mine-33a06-default-rtdb.firebaseio.com", / "email": "YOUR_FIREBASE_USER_EMAIL", / "password": "YOUR_FIREBASE_PASSWORD", / "telegram_token": "", /..."
- Previous fragment: "YOUR_PROJECT"
- Current fragment: "mine-33a06"

### 2026-12-17T13:50:48.455Z | saved | config.json
- Summary: Line 1: replaced 1 line with 8 lines.
- Before: 2 lines | 219 chars | hash 0f6618e16630 | preview: "{"api_key":"YOUR_FIREBASE_WEB_API_KEY","database_url":"https://YOUR_PROJECT-default-rtdb.firebaseio.com","email":"YOUR_FIREBASE_USER_EMAIL","password":"YOUR_FIREBASE_PASSWORD","telegram_token":"","telegram_chat_id":""}"
- After: 9 lines | 244 chars | hash dfc7b6dd9d81 | preview: "{ / "api_key": "YOUR_FIREBASE_WEB_API_KEY", / "database_url": "https://YOUR_PROJECT-default-rtdb.firebaseio.com", / "email": "YOUR_FIREBASE_USER_EMAIL", / "password": "YOUR_FIREBASE_PASSWORD", / "telegram_token": "",..."
- Previous fragment: ""api_key":"YOUR_FIREBASE_WEB_API_KEY","database_url":"https://YOUR_PROJECT-default-rtdb.firebaseio.com","email":"YOUR_FIREBASE_USER_EMAIL","password":"YOUR_FIREBASE_PASSWORD","t..."
- Current fragment: ""api_key": "YOUR_FIREBASE_WEB_API_KEY", / "database_url": "https://YOUR_PROJECT-default-rtdb.firebaseio.com", / "email": "YOUR_FIREBASE_USER_EMAIL", / "password": "YOUR_FIREBASE..."

### 2026-12-17T13:50:46.018Z | saved | config.example.json
- Summary: Line 1: replaced 1 line with 8 lines.
- Before: 2 lines | 219 chars | hash 0f6618e16630 | preview: "{"api_key":"YOUR_FIREBASE_WEB_API_KEY","database_url":"https://YOUR_PROJECT-default-rtdb.firebaseio.com","email":"YOUR_FIREBASE_USER_EMAIL","password":"YOUR_FIREBASE_PASSWORD","telegram_token":"","telegram_chat_id":""}"
- After: 9 lines | 244 chars | hash dfc7b6dd9d81 | preview: "{ / "api_key": "YOUR_FIREBASE_WEB_API_KEY", / "database_url": "https://YOUR_PROJECT-default-rtdb.firebaseio.com", / "email": "YOUR_FIREBASE_USER_EMAIL", / "password": "YOUR_FIREBASE_PASSWORD", / "telegram_token": "",..."
- Previous fragment: ""api_key":"YOUR_FIREBASE_WEB_API_KEY","database_url":"https://YOUR_PROJECT-default-rtdb.firebaseio.com","email":"YOUR_FIREBASE_USER_EMAIL","password":"YOUR_FIREBASE_PASSWORD","t..."
- Current fragment: ""api_key": "YOUR_FIREBASE_WEB_API_KEY", / "database_url": "https://YOUR_PROJECT-default-rtdb.firebaseio.com", / "email": "YOUR_FIREBASE_USER_EMAIL", / "password": "YOUR_FIREBASE..."

### 2026-12-17T13:50:15.123Z | saved | esp32/MineSafety/secrets.h
- Summary: Line 6: replaced 1 line with 1 line.
- Before: 7 lines | 296 chars | hash e1c142a1ce80 | preview: "#define WIFI_SSID "OnePlus Nord CE 2 Lite 5G" / #define WIFI_PASSWORD "AKTM@2231" / #define API_KEY "AIzaSyAabtFwkerIlC0kL3PKbGCfpkTuMmPWhTc" / #define DB_URL "https://mine-33a06-default-rtdb.firebaseio.com" / #define..."
- After: 7 lines | 283 chars | hash 14fbf22c59ff | preview: "#define WIFI_SSID "OnePlus Nord CE 2 Lite 5G" / #define WIFI_PASSWORD "AKTM@2231" / #define API_KEY "AIzaSyAabtFwkerIlC0kL3PKbGCfpkTuMmPWhTc" / #define DB_URL "https://mine-33a06-default-rtdb.firebaseio.com" / #define..."
- Previous fragment: "YOUR_FIREBASE_PASSWORD"
- Current fragment: "AKTM@2231"

### 2026-12-17T13:50:09.849Z | saved | esp32/MineSafety/secrets.h
- Summary: Line 4: replaced 1 line with 1 line.
- Before: 7 lines | 298 chars | hash 23e7cf51e883 | preview: "#define WIFI_SSID "OnePlus Nord CE 2 Lite 5G" / #define WIFI_PASSWORD "AKTM@2231" / #define API_KEY "AIzaSyAabtFwkerIlC0kL3PKbGCfpkTuMmPWhTc" / #define DB_URL "https://YOUR_PROJECT-default-rtdb.firebaseio.com" / #defi..."
- After: 7 lines | 296 chars | hash e1c142a1ce80 | preview: "#define WIFI_SSID "OnePlus Nord CE 2 Lite 5G" / #define WIFI_PASSWORD "AKTM@2231" / #define API_KEY "AIzaSyAabtFwkerIlC0kL3PKbGCfpkTuMmPWhTc" / #define DB_URL "https://mine-33a06-default-rtdb.firebaseio.com" / #define..."
- Previous fragment: "YOUR_PROJECT"
- Current fragment: "mine-33a06"


## Hot Files
- esp32/MineSafety/secrets.h (9 tracked changes)
- config.json (6 tracked changes)
- .gitignore (2 tracked changes)
- config.example.json (2 tracked changes)
- firebase_rules.json (2 tracked changes)
- app.py (1 tracked changes)
- esp32/MineSafety/MineSafety.ino (1 tracked changes)

## Git Snapshot
- fatal: not a git repository (or any of the parent directories): .git

## GitHub Snapshot
GitHub context unavailable: Could not determine the GitHub repository from origin remote: fatal: not a git repository (or any of the parent directories): .git

## Graphify Snapshot
Graphify report not found. Generate Graphify output if you want architecture-aware memory excerpts here.

## Project Planner
- Project planner is not configured yet. Enable it in the chat panel to generate a time-based todo list and progress rescue briefs.

## Agent Notes
- If a future task asks what changed recently, start with `Recent Changes`, `Tracked Snapshots`, `Hot Files`, and `Git Snapshot`.
- If a future task asks how the project is organized, combine this file with `graphify-out/GRAPH_REPORT.md`.
- If a future task needs repository-level context, use `Package Snapshot`, the GitHub snapshot, and the Graphify snapshot before rescanning broad parts of the repo.
