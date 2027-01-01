 <p align="center">
  <img src="resources/images/logo.png" width="180" alt="SortPilot Logo">
</p>

<h1 align="center">SortPilot</h1>

<p align="center">
  <strong>Smart file organization. Your files, your control.</strong>
</p>

<p align="center">
  A desktop application designed to make file organization simpler, smarter, and more manageable.
</p>

---

## Overview

Keeping files organized can become a repetitive and time-consuming task, especially as folders accumulate documents, images, videos, archives, and other files.

**SortPilot** aims to simplify this process by helping users organize their files through customizable rules, intelligent grouping based on file information, and a clear preview of proposed changes before anything is moved.

Rather than forcing users into a fixed folder structure, SortPilot gives them control over how their files should be organized.

## What We Aim to Build

SortPilot is designed to provide a complete file organization workflow:

1. **Select a Folder** – Choose the folder you want to organize.
2. **Scan Files** – Analyze the files and collect relevant information.
3. **Configure Rules** – Define how files should be categorized using customizable organization rules and presets.
4. **Generate an Organization Plan** – Determine suitable destinations for files based on the selected configuration.
5. **Preview Changes** – Review the proposed organization before applying it.
6. **Apply Changes** – Move files according to the approved plan.

## Planned Features

- **Custom Organization Rules** – Define file categories using extensions and filename keywords.
- **Organization Presets** – Use predefined configurations or create your own.
- **Automatic File Categorization** – Group files based on their properties and configured rules.
- **Related File Detection** – Identify files that may belong together.
- **Organization Preview** – See proposed file destinations before applying changes.
- **Conflict Handling** – Handle destination conflicts without silently overwriting existing files.
- **Operation History** – Keep track of organization operations.
- **Rollback Support** – Provide a way to reverse supported file operations.
- **Folder Monitoring** – Support monitoring selected folders for newly added files.

## Design Philosophy

SortPilot is built around a few core principles:

- **User Control** – Users decide how their files are organized.
- **Safety First** – Changes should be reviewed before being applied.
- **Customization** – Organization rules and presets should adapt to different workflows.
- **Privacy** – File organization happens locally, without requiring cloud services or user accounts.
- **Simplicity** – Powerful functionality should remain accessible through a straightforward interface.

## Technology Stack

- **Language:** C++20
- **GUI Framework:** Qt 6 Widgets
- **Build System:** CMake
- **Database:** SQLite
- **Testing:** GoogleTest

## Project Status

SortPilot is currently under active development. Its interface and core functionality are being implemented incrementally.

The feature list above describes the intended direction of the project and does not imply that every feature is already complete.

---

<p align="center">
  <strong>SortPilot</strong><br>
  Your files, your control.
</p>