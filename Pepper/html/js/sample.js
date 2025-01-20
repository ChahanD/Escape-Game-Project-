// JavaScript file: sample.js
QiSession(function (session) {
    session.service("ALMemory").then(function (ALMemory) {
        console.log("Service ALMemory accessible.");

        // Gestion du bouton "Commencer"
        document.getElementById("startButton").addEventListener("click", function () {
            console.log("Bouton Commencer cliqué.");
            ALMemory.raiseEvent("DialogInput", "Start");
        });

    }).catch(function (error) {
        console.error("Erreur avec ALMemory :", error);
    });
}, function () {
    console.error("Impossible de se connecter à QiSession.");
});
