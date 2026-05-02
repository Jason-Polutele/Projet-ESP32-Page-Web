<?php
// Valeur par défaut
$valeur = "Aucune donnée";

// Active l'affichage des erreurs (utile en développement)
error_reporting(E_ALL);
ini_set('display_errors', 1);

// Fichier où sera stockée la dernière valeur envoyée par l'ESP32
$file = __DIR__ . "/valeur.txt";

// -----------------------------
// TRAITEMENT DES REQUÊTES POST
// -----------------------------
if ($_SERVER['REQUEST_METHOD'] === 'POST') {

    if (isset($_POST['valeur'])) {
        $valeur = $_POST['valeur'];

        // Enregistre la valeur dans un fichier texte
        if (file_put_contents($file, $valeur) !== false) {
            echo "Valeur enregistrée : " . $valeur;
        } else {
            echo "Erreur lors de l'écriture du fichier.";
        }
    } else {
        echo "POST reçu mais aucune valeur fournie.";
    }

    exit; // On ne charge pas la page HTML après un POST
}

// -----------------------------
// TRAITEMENT DES REQUÊTES GET
// -----------------------------
if (file_exists($file)) {
    $valeur = file_get_contents($file);
}
?>
<!DOCTYPE html>
<html lang="fr">
<head>
<meta charset="UTF-8">
<title>Donnée ESP32</title>
<meta http-equiv="refresh" content="2">

<style>
    body {
        font-family: Arial, sans-serif;
        text-align: center;
        margin-top: 50px;
    }
    .box {
        display: inline-block;
        padding: 20px 40px;
        border: 2px solid #333;
        border-radius: 12px;
        font-size: 28px;
        background-color: #f2f2f2;
        margin-bottom: 30px;
    }
    button {
        padding: 12px 25px;
        font-size: 18px;
        margin: 10px;
        cursor: pointer;
    }
</style>
</head>

<body>

<h1>Valeur reçue depuis l'ESP32</h1>

<div class="box">
    <?php echo htmlspecialchars($valeur); ?>
</div>

<h2>Commandes</h2>

<button onclick="fetch('http://192.168.100.126/led')">
    Allumer LED
</button>

<button onclick="fetch('http://192.168.100.126/son')">
    Activer Buzzer
</button>

</body>
</html>
