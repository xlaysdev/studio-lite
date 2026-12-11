# Roblox publishing integration (planned)

Roblox Studio Lite is an independent editor. Publishing must use Roblox's official APIs and must not pretend to upload a place file unless the official endpoint supports that workflow.

## API key setup
1. Open the Roblox Creator Dashboard / Open Cloud configuration page from the official Roblox site.
2. Create a dedicated API key with the minimum required permissions for the specific experience and publishing endpoint.
3. Restrict the key to the experience(s) you own, and configure expiration/IP restrictions when offered.
4. Copy the key once and paste it into Studio Lite's **Settings → Roblox Open Cloud** dialog (planned UI).
5. The app should store it using the operating system's credential store (Windows Credential Manager, macOS Keychain, Linux Secret Service), not in project files, source control, plain config, logs, or crash reports.
6. Revoke the key in Creator Dashboard immediately if it is exposed.

## Security requirements before implementation
- Never commit API keys to GitHub or embed them in binaries.
- Never ask users to paste keys into chat, issues, telemetry, or debug logs.
- HTTPS only; validate endpoint and response; redact Authorization headers and key values.
- Use least-privilege scopes and display the target universe/place before publishing.
- Require explicit confirmation for every publish action; show status and errors.
- Avoid sending a local project to any endpoint until the supported API's file format, request shape, permission scope, and limits are verified against current official documentation.
- If an API key cannot securely be stored on the target OS, offer session-only use rather than insecure persistence.

## Current status
The application currently has no API-key UI, credential storage, Roblox authentication, or publishing implementation. This document is a design/security checklist, not a claim that publishing works.

## Official references
- Roblox Open Cloud overview: https://create.roblox.com/docs/cloud
- Roblox Open Cloud API reference: https://create.roblox.com/docs/cloud/reference
- Creator Dashboard: https://create.roblox.com/
