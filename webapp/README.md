# Web application

Files:
- `index.html` – full UI (user + admin)
- `core.js` – Firebase Realtime Database logic

Also create `config.js` (not committed – contains secrets):

```js
const firebaseConfig = { /* Firebase web config */ };
const ADMIN_PASSWORD = "your-admin-password";
```

Live: https://iotcharging.vercel.app/

Full `index.html` and `core.js` source files are provided in the project delivery package and should be placed in this folder (or uploaded via Release).
