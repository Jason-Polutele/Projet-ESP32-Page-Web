📡 Projet ESP32 – Serveur Web & Machine Virtuelle

Ce projet permet de faire communiquer un ESP32 avec une machine virtuelle Linux via un serveur web en PHP.  
L’ESP32 envoie une valeur au serveur, qui l’affiche dans une page web.  
La page web permet aussi de contrôler la LED et le buzzer de l’ESP32.

🎯 Objectif du Projet

- Comprendre la communication HTTP entre un microcontrôleur et un serveur  
- Configurer un serveur Apache/PHP dans une machine virtuelle  
- Créer une interface web simple  
- Contrôler du matériel (LED, buzzer) depuis une page web  

🧰 Liste du matériel utilisé

- Microcontrôleur ESP32 DevKit
- LED (x1)
- Résistance 220 Ω (pour la LED)
- Buzzer passif (x1)
- Câbles Dupont (Mâle–Mâle / Mâle–Femelle)
- Breadboard (plaque d’essai)
- Câble USB (pour alimenter l’ESP32)

🛠️ Logiciels utilisés :
- Machine virtuelle (dans notre cas : Ubuntu par OracleVirtualBox) avec connexion réseau (mode Bridge recommandé)
- Arduino IDE (Partie programmation)
- Apache (serveur web)
Notepad++ (Création et configuration des fichiers .php)

📁 Contenu du projet

- Arduino/ : tous les codes ESP32 utilisés dans le TP  
- PageWeb/ : fichiers du serveur  
- Montages/ : schémas de montage 
- VM.md : configuration de la machine virtuelle  
- README.md : ce fichier

🔧 Fonctionnement 

1. L’ESP32 se connecte au WiFi.  
2. Il envoie régulièrement une valeur au serveur via une requête POST.  
3. Le serveur enregistre la valeur dans `valeur.txt`.  
4. La page web affiche la dernière valeur reçue.  
5. Deux boutons permettent d’envoyer des commandes à l’ESP32 :
   - `/led` pour allumer la LED  
   - `/son` pour activer le buzzer  