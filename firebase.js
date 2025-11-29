import { initializeApp } from "firebase/app";
import { getDatabase, ref, onValue } from "firebase/database";
import "firebase/database";

// Your web app's Firebase configuration
const firebaseConfig = {
  apiKey: "AIzaSyCFX4xs4RiQ-6d37l00iqaiWFs2WiP1BAM",
  authDomain: "mushroom-d920c.firebaseapp.com",
  projectId: "mushroom-d920c",
  storageBucket: "mushroom-d920c.firebasestorage.app",
  messagingSenderId: "72005951080",
  appId: "1:72005951080:web:34b91cc689a4429fdae5dd"
};

// Initialize Firebase
const app = initializeApp(firebaseConfig);
const db = getDatabase();

export { db, ref, onValue };
