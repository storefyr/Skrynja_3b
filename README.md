# Skrynja 3B

Sailfish OS GUI-applikation til Jolla Phone 2026, der kommunikerer med Mistral AI's kodningsagent **Vibe Code** gennem **Agent Client Protocol (ACP)**.

## Arkitektur

```
┌─────────────────────────────┐
│  QML-brugerflade (Qt 5.6)   │
│  ├── MainPage (chat)        │
│  ├── SettingsPage           │
│  └── CoverPage              │
├─────────────────────────────┤
│  AcpClient (C++/Qt)         │
│  JSON-RPC 2.0 over stdio    │
├─────────────────────────────┤
│  Vibe Code agent proces     │
│  (lokal proces på enheden) │
└─────────────────────────────┘
```

## Protokol

ACP bruger JSON-RPC 2.0 med newline-afgrænsede beskeder over proces-stdio:

- `initialize` — håndtryk med protokolversion og klientkapabiliteter
- `prompt` — send en impuls til agenten (understøtter streaming)
- `prompt/stream` — notifikation med tekst-chunk under streaming
- `prompt/complete` — notifikation når svaret er færdigt
- `tool/call` — notifikation når agenten kalder et værktøj
- `agent/status` — statusopdateringer ("tænker", "arbejder", etc.)
- `cancel` — afbryd en igangværende anmodning
- `shutdown` — luk forbindelsen pænt

## Filstruktur

```
harbour-skrynja3b/
├── src/
│   ├── main.cpp          # Indgangspunkt, registrerer AcpClient i QML
│   ├── acpclient.h       # ACP-klient header
│   └── acpclient.cpp     # ACP-klient implementering
├── qml/
│   ├── skrynja3b.qml     # Hovedvindue
│   ├── cover/CoverPage.qml
│   └── pages/
│       ├── MainPage.qml   # Chat-brugerflade
│       └── SettingsPage.qml
├── rpm/
│   ├── harbour-skrynja3b.spec
│   └── harbour-skrynja3b.yaml
├── harbour-skrynja3b.pro  # qmake build-fil
├── harbour-skrynja3b.desktop
└── README.md
```

## Build

Bygges med Sailfish OS SDK:

```bash
cd harbour-skrynja3b
qmake harbour-skrynja3b.pro
make
```

## Målmaskine

- **Jolla Phone 2026**
- Sailfish OS
- aarch64
- Qt 5.6
