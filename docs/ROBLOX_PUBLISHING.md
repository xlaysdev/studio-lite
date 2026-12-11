# Roblox Open Cloud publishing

Studio Lite now includes a session-only RBXLX publish dialog under File → Publish to Roblox Open Cloud. It uploads the currently opened `.rbxlx` file to an existing place and requests a published version. The UI confirms before sending, masks the key field, and does not write the key to disk or project files. No publishing action is automatic.

## Create a key
1. Go to the [Roblox Creator Dashboard](https://create.roblox.com/) and open the API Keys page.
2. Create a user-owned API key dedicated to this editor/publishing task.
3. Restrict it to the intended experience.
4. Grant the `universe-places:write` permission for the selected experience (the POST Place Publishing API used by this app). Use minimum access only.
5. Copy the key and paste it into the app's publish dialog. The dialog keeps it only in memory for the request.
6. If the key leaks, revoke it in the Creator Dashboard.

## IDs
- **Universe ID**: the experience's ID in Creator Dashboard.
- **Place ID**: select the exact place you want to update under that experience. The Place ID is shown in its dashboard URL.

## What the app sends
It uses HTTPS `POST` to the documented Place Publishing endpoint:
`https://apis.roblox.com/universes/v1/{universeId}/places/{placeId}/versions?versionType=Published`
with `x-api-key` and the RBXLX bytes as `application/xml`. It reports the returned version number or the API's error response.

## Important limitations
- This currently accepts `.rbxlx` only, because Studio Lite has no binary `.rbxl` support yet.
- It publishes to an **existing** place; it does not create a new experience/place or authenticate a Roblox user login.
- Publishing replaces the selected place's live version. The app asks for confirmation first.
- Roblox's API has limits for certain instance types; see the official guide before publishing complex places.
- API keys are session-only and not persisted. Never put them in GitHub, screenshots, bug reports, chat, or project files.

## Official documentation
- [Place publishing guide](https://create.roblox.com/docs/cloud/guides/usage-place-publishing)
- [API key setup](https://create.roblox.com/docs/cloud/auth/api-keys)
- [Open Cloud reference](https://create.roblox.com/docs/cloud/reference)
