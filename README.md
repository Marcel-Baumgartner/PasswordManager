# Password Manager (Work in Progress)

## Status

This project is currently work in progress and not feature-complete.
Expect bugs, missing features, and ongoing changes.

---

## Overview

This application is a lightweight password manager designed for **small business owners and freelancers** who manage multiple clients.

It helps organize and store login credentials for different platforms used by each client.

---

## Concept

Many small businesses handle multiple accounts across platforms (e.g. websites, social media, services) for different clients.

This tool provides a simple way to:

* group credentials by client
* store platform-specific login data
* quickly access and manage those credentials

---

## Features

### Profile Management

* Create and manage multiple client profiles
* Each profile represents a customer or project
* Prevent duplicate profile names

### Entry Management

* Store multiple entries per profile
* Each entry includes:
  * Platform
  * Email
  * Username
  * Password
    
* Add, edit, and delete entries dynamically

### Profile List

* Overview of all created profiles
* Select a profile to view its stored credentials

### Search

* Filter profiles using a search bar
* Case-insensitive search

### Persistence

* Data is stored locally in JSON files
* Each profile is saved as a separate file

---

## Tech Stack

* C++
* SFML
* Dear ImGui
* nlohmann/json

---

## Note

This project is primarily a **learning project** and is being actively developed.

---

## Usage

Currently, the application allows you to:

1. Create a new profile
2. Add login entries (platform, email, username, password)
3. Save profiles locally
4. Browse and search existing profiles

---

## Disclaimer

This project is **not secure yet** and should not be used for storing sensitive real-world credentials.
