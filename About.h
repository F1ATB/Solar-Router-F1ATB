/*
  PV Router / Routeur Photovoltaïque 
  ****************************************
  
  RMS=Routeur Multi Sources

  Choix de 10 sources différentes pour lire la consommation électrique en entrée de maison
  - lecture de la tension avec un transformateur et du courant avec une sonde ampèremétrique (UxI)
  - lecture des données du Linky (Linky)
  - module (JSY-MK-194T) intégrant une mesure de tension secteur et 2 sondes ampèremétriques (UxIx2)
  - module (JSY-MK-333) pour une installation triphasé
  - Lecture passerelle Enphase - Envoy-S metered (firmware V5 et V7,V8)
  - Lecture avec Shelly Em
  - Lecture avec Shelly Pro Em
  - Lecture compteur SmartG 
  - Lecture compteur HomeWizard
  - Lecture via MQTT
  - Lecture depuis un autre ESP depuis une des sources citées plus haut
  
  En option une à 4 mesures de température en interne (DS18B20), en externe ou via MQTT est possible.

  Historique des versions
  - V9.00_RMS 
    Stockage des températures avec une décimale
    Simplification changement de nom de réseau WIFI
    Choix mode Wifi avec ou sans veille
    Sélection source de température
    Source de puissance reçue via MQTT
    Souscription MQTT à une température externe
    Souscription MQTT pour forcer On ou Off les actionneurs.
  - V9.01_RMS fonctionne avec la bibliothèque ESP32 Version 2.0.17
    Validation Pva_valide pour les Linky en CACSI
  - V9.02_RMS fonctionne avec la bibliothèque ESP32 V 3.01 . 
    Suite au passage de la bibliothèque ESP32 en Version 3.01 importants changement pour le routeur sur le WIFI, les Timers, Le Watchdog et la partition mémoire FLASH. 
    Attention à ne pas utiliser la bibliothèque ESP32 en Version 3.00, elle est bugée et génère 20% de plus de code.
    Filtrage des températures pour tolérer une perte éventuelle de mesure
  - V9.03_RMS 
    Suite au changement de bibliothèque ESP32 en V3.0.1, le scan réseau pour un changement de nom de WIFI ne fonctionnait plus. Scan fait maintenant au boot.
  - V10.00 
    OTA par le Web directement en complément de l'Arduino IDE
    Modification des calculs de puissance en UxIx3 pour avoir une représentation similaire au Linky (Merci PhDV61)
    Modification de la surveillance Watchdog
  - V11.00
    Possibilité de définir le SSID et le mot de passe du Wifi par le port série
    Import / Export des paramètres et actions
    Relance découverte MQTT toutes les 5mn
    Re-écriture de la surveillance par watchdog suite au changement de bibliothèque 3.0.x carte ESP32
    Estimation temps equivalent d'ouverture max du Triac et relais cumulée depuis 6h du matin. Prise en compte de la puissance en sin² du mode découpe
    Correction d'un bug de syntaxe non détecté par le compilateur depuis la version V9 affectant les communications d'un ESP esclave vers le maître
    Affichage de l'occupation RAM
  - V11.10
    Nouvelle source de mesure Shelly Pro Em
  - V11.11
    Correction bug mesure de température distante
  - V11.12
    Correction bug mesure données Shelly Em suite évolution bibliothèque ESP32 V3.0.2
  - V11.13
    Correction bug sur export des paramètres
  - V11.14
    Correction bug choix sortie 0V ou 3.3V actif
  - V11.15
    Correction bug sur export des paramètres
  - V11.16
    Modification pour pouvoir faire des imports de paramètres avec Firefox
  - V11.17
    Compilation avec la nouvelle version 3.03 de la carte ESP32
  - V11.18
    Recherche de la couleur Tempo non plus chez EDF mais RTE (sauf pour senseur Linky)
    Améliorations UxIx3
  - V11.19
    Nouvelle adresse de recherche Tempo chez  RTE (sauf pour senseur Linky) plus simple
    Compilation avec la bibliothèque V3.0.4 pour l'ESP32
  - V11.20
    Compilation avec la bibliothèque V3.1.0-RC1 pour l'ESP32
  - V12.00
    Jusqu'à 4 capteurs de température DS18B20 ou extérieurs
    Offset sur les températures si besoin de corriger les mesures
    Rajout d'informations en sortie MQTT
    Les Actions peuvent être conditionnées à l'état d'autres Actions sur le même ESP32 ou un distant
    RAZ des historiques sur demande
  - V12.01
    Correction bug sur les dixièmes de degrés des températures
  - V12.03
    Corrections sur les multiplications et divisions de float par une constante
  - V12.04
    Mise à jour Shelly Em Pro
    Clarification mise en page Actions
  - V12.05
    Correction bugs Duree_Relais dans Mqtt.ino et débordement micros() dans Source_UxI.ino 
  - V12.06
    Compilation avec une partition mémoire  NoFS  suite à comportement anormal du watchdog. 
  - V13.00
    Compilation à faire avec une partition mémoire  NoFS. 
    Conditionnement Actions par d'autres actions différentes pour chaque tranche horaire.
    Introduction Mot de passe/Clé d'accès pour modifier les paramètres ou actions
    MQTT: un prefixe pour la déclaration et un autre pour la publication de l'état
    Si Action inactive arrêt envoi commande Off sur relais distant.
    Création d'une hysteresis sur les température si Tinf<Tsup
    Choix de la connexion, WIFI avec Internet, WIFI sans internet ou pas de WIFI (mode AP)
    Retrait du watchdog. Il ne fonctionne plus, sauf si on retire des lignes de code sur des sujets qui n'ont rien à voir. Problème occupation/débordement mémoire ? Pas clair.
    Choix des couleurs sur les pages Web
    Choix de l'horloge :internet,Linky,Interne ou Secteur
    Choix paramétrage en mode standard ou expert.
  - V13.01
    Mystère du watchdog qui fait planter les ESP esclaves après quelques minutes, bien que plus présent. Il faut lui dire de ne pas s'activer avec un esp_task_wdt_deinit(); en début de programme
    RAZ du JSY-MK-194 quand on demande un RAZ dans la page paramètre
    Enrichissement des messages MQTT pour l'option Linky avec les énergies par index.
  - V13.02
    Rajout delai de 100ms après RAZ du JSY-MK-194
    Correction Shelly Pro Em
  - V13.03
    Bug corrigé : variable non initialisée en l'abscence de Triac
    Mise en cache du navigateur (5mn) de certaines pages pour accélerer le chargement
  - V14
    Carte ESP32 Wroom avec écran 320*240
    Envoi température CPU en MQTT
    Notes mesurant la qualité des échanges entre ESP32
    Correction bug calcul Energie avec Horloge Linky
  - V14.01
    Correction bug MesurePower UxI
  - V14.02
    Re-introduction du Watchdog avec une table de partition personalisé fichier : partitions.csv
    Correction bug absence lecture état actions
  - V14.03
    Forcer l'affichage normal, non miroir sur l'écran. Selection automatique de l'écran
  - V14.04
    Modif pour Shelly Pro Em ligne  245
    Retrait mode miroir pour les écrans
  - V14.10
    Modif pour Shelly Pro Em de Dash
    Introduction ESP32-ETH01 : Ethernet
  - V4.11
    Prise en compte des chips model D0WDQ6 qui fonctionne en WiFi bien que non V3
  - V14.20 
    Possibilité de remplacer les 2 LEDs par un mini écran SSD1306,SSD1309 ou SH1106
    Augmentation de la taille de l'identifiant ESP32 MQTT
    Source HomeWizard
    Correction Nom serveur si Ethernet
  - V14.21
    Shelly Em Gen3
    Courbe sur 10mn des ouvertures de Triac ou SSR
    Choix d'affichage des courbes de VA
    RAZ pour JSY-MK-333G
  - V14.22
    Distintinction des ESP32U en version "ESP32-D0WD" et WT-ETH01 (Ethernet)
  - V14.23
    MQTT : envoi facteur de puissance sans unité et envoi STGE du Linky
  - V14.24
    Bug affichage ouverture action 2s
    Bug affichage puissance HomeWizard. Modif ValJsonSG().
  - V14.25
    Affichage des autres routeurs en page d'accueil 
  - V15.00
    Retrait température CPU dans les données brutes. Plus défini par Espressif
    Reaction plus dynamique à choisir dans le cas d'un CACSI et légère surproduction 
    Si source de données de puissance externe, le nom du routeur s'affiche en plus de l'IP 
    Correction décodage Smart Gateway  ValJsonSG  
    Choix durée allumage écran LCD
    Affichage des puissances Max du jour 
    Sortie au format PWM pour les Actions
    Choix du Timeout en cas de coupure de la communication
    Pilotage des Actions par MQTT : tOnOff,Mode,SeuilOn,SeuilOff,OuvreMax,Periode (Topic=DeviceName/Nom_Action)
    Favicon
  - V15.01
    Nettoyage code html, javascript,css (Merci Michy)
    Connexion Wifi :extension du timeout et 2 tentatives avant de déclarer une erreur (Merci Lolo69)
  - V15.02
    Modifications proposée par Lolo69 sur les connexions WIFI avec le Shelly
    Rajout du nom du routeur dans le titre des pages HTML
  - V15.03
    Arrêt par stop() de toutes les connexions WIFI comme proposé par Lolo69
  - V15.04
    Correction conflit Wifi/OLed
    Fin message Shelly non plus sur Timeout mais chaine de caractères. A vérifier avec tous les modèles de Shelly. Codage d'après ChatGPT
  - V15.05
    Si plusieurs  AP même SSID, choix du niveau le plus élevé
    Telnet port 23 identique au port série USB si liaison ethernet/wifi
  - V15.06
    Correction affichage IP
  - V15.07
    Modif lecture Shelly Em
  - V15.08
    Possibilité de trouver le réseau WIFI par WPS. Modif proposée par SR19
    Amélioretion renouvellement token Enphase proposée par SR19
    Création d'une source de puissance non définie pour la première mise en route
  - V15.09
    Estimateur injection proposé par Ludovic35
  - V15.10
    Modification recurrence sortie MQTT pour accepter 1s
    Affichage adresse IPV6
  - V15.11
    Création du mode Demi-Sinus 
    Forçage des Actions en page d'Accueil inactif si mot de passe non valide
    ValJson Test pour différencier SG et HW
    Retour à 200ms la période d'appel des Shelly pour éviter une saturation
  - V15.12
    Adaptation récurrence d'appel UxIx3 et Shelly
    Correction bug en mode point d'accès isolé
  - V16.00
    Introduction du filtrage PID
  - V16.01
    Possibilité de choisir un routeur maître en Horloge
    Correction bug affichage Action
    Blocage integrateur I du PID à 50 si non utilisé
  - V16.02
    Correction bug d'affichage page paramètres
  - V16.03
    Initialisation intégrateur PID à 100 pour ne pas ouvrir au démarrage
    Affichage adresse IP .local
  - Version 16.04     
    Arrondi des retards modifié.
    Prise en compte du mode DemiSinus dans MQTT.ino.
  - Version 16.05
    Mise en page retravaillée.
    Ajout d’un graphique temps réel pour les calculs du PID.
    Intégration des informations RTE Tempo (jour et lendemain) via MQTT.
    Correction d’un bug sur les couleurs par défaut.
  - Version 16.06
    Corrections de bugs :
    Problème PVAI_M dans CACSI.
    Icône favicon SVG.
    Modification de l’ordre de téléchargement des JS pour les pins des Actions.
    Restauration des anciens coefficients PID après des essais non sauvegardés.
  - Version 16.07
    Découpage des gros fichiers JavaScript pour éviter les problèmes de mémoire serveur.
  - Version 16.08
    Correction d’un bug sur l’entrée "ouverture max".
  - Version 16.09
    Amélioration de la mise en page d’accueil sur smartphone.
    Masquage des données de la deuxième sonde de puissance si non nommée explicitement.
    Optimisation des appels AJAX répétitifs en cas d’erreur.
  - Version 16.10
    Recadrage mesures curseur sur page d'accueil
    Correction bug choix Pmqtt
  - Version 17.00
    Changement de la table de partitions pour ajouter une partition dédiée au stockage de fichiers de données. ATTENTION OTA pas possible depuis les anciennes versions.
    State Class measurement pour les puissances envoyés vers HA
    Nettoyage du code. Merci à Michel, Piamp, ChatGPT et Gemini
    Sélection de la vitesse en bauds pour UxIx2 ou UxIx3
    Réglage de l'ouverture  du Triac ou du SSR en mode ON et en mode Forcé
    Redémarrage ESP32 si en mode AP (émission WiFi) depuis plus de 5mn sans l'avoir demandé 
    Choix du hostname pour un accès hostname.local
    Choix du fuseau horaire et en option un serveur NTP
    Icone pour affichage sur Chrome/Android
    Choix de la disposition des graphiques en page d'accueil
    Choix des écrans 2.4 ou 2.8 pouces en résistif ou capacitif
  - Version 17.01
    Correction bug sur le choix du GPIO du capteur de température et des GPIOs analogiques.
  - Version 17.02
    Correction bug sur le choix Enphase et Shelly.
  - Version 17.03
    Correction bug sur le choix des GPIOs.
    Enregistrement Ordre reçu par MQTT
  - Version 17.04
    Erreur sur l'affichage du numéro de version en 17.03
  - Version 17.05
    Changement fuseau horaire de la réunion en RET-4
    Correction bug mise à l'heure
  - Version 17.06
    Correction sauvegarde à minuit
    Correction affichage des graphiques en page d'Accueil
    Modification curseur page Actions (Merci 59jag)
  - Version 17.07
    Un grand Merci à Michel H qui a enlevé tous les warnings de compilation de la V17.06
    Correction bug durée ESPON
    Changement de fonte dans LCD.ino
    Correction  sur sortie MQTT en triphasé.
  - Version 17.08
    Correction bugs envoi Triphasé et Enphase par MQTT 
  - Version 17.09
    Choix recherche adresse IP par résolution mDNS de http://envoy.local pour les sources Enphase. 
  - Version 17.10
    Correction bug state_class non initialisé sur envoi MQTT. 
    Rajout de GPIOs pour connecter une sonde de température
  - Version 17.11
    Retrait ancienne méthode stockage parametres.(On gagne de la place en mémoire FLASH).
    Retrait courbe Energie sur 1an faisant double emploi avec Energie Soutirée/Injectée par jour. 
  - Version 17.12
    Sauvegarde des données en fin de journée, enlevées par erreur en V17.11
  - Version 17.13
    RAZ en début de journée de l'énergie quotidienne, enlevée par erreur en V17.11
  - Version 17.15
    Masque "Ouverture si forcée" dans le cas On/Off
    Sauvegarde à minuit des energies pour  restitution après une coupure de courant.
    Affiche l'heure sur les sliders des périodes
  - Version 17.16
    Introduction écran 3.2 pouces ESP32-2432S032C capacitif
    Correction bug sur curseurs avec Firefox
  - Version 17.17
    Correction bug heure sur IT 10ms ou 20ms
  - Version 17.18
    Correction bug initialisation Ki en cas de CACSI dans GestionOverproduction
  - Version 17.19 
    Affichage nouveau modèle de cartes graphique sur page Données Brutes.
    Modifs PHDV61
    UxIx3    :  Affichage des compteurs "type Linky" en page "Accueil", et restauration des valeurs exactes injectées et soutirées vues par le MK333 
                sur les 3 phases dans la page "Données brutes". Ajout en page données brutes des puissances instantanées sur chaque phase "+" ou "-"
    Stockage :  Sauvegarde à minuit :  remplacement des valeurs exactes totales soutirées et injectées MK333 par les valeurs calculées "nettes Linky"
    Sauvegarde des compteurs d'Energie en flash avant reset ou upload OTA demandé, puis restauration de ces mêmes compteurs au re-démarrage.
    Modifications faites à l'aveugle pour UxI. Testées pour Linky et UxIx3. Pour les autres types de mesure qui stockent et donnent des totaux, 
    cela devrait fonctionner ok comme pour le Linky.
    Attention, en cas de téléchargement IDE Arduino, on ne bénéficie pas du stockage-restauration sauf à avoir fait un reset auparavant pour stocker 
    les dernières valeurs d'Energie. Et sinon, mettre à jour "manuellement" le fichier "EnergieMinuit.eng" (comme aussi en cas de panne Elec).
  - Version 17.20
    Stockage adresse IP Enphase après decouverte par mDNS
    Mise à jour accès WPS pour s'adapter à la bibliothèque ESP 3.3.6
  - Version 17.21
    Prise en compte Shelly 3EM-63 Gen3 Triphasé
  - Version 17.22
    Re-ecriture Source Enphase pour s'adater à la version D8.3.5528. Merci à rdsoft30 et les nombreux autres participants pour s'adapter à la nouvelle version.
    Fourniture dans le message Source externe des tensions et courants pour la variante du programme adaptée aux Véhicules Electriques
  - Version 17.23
    Amélioration du code pour Source Enphase par rdsoft30 et remarques Michy
  - Version 17.24
    Retrait Tension et courant V17.22 car bugé.
  - Version 17.25
    Fourniture (nouvelle version) dans le message Source externe des tensions et courants pour la variante du programme adaptée aux Véhicules Electriques 
  - Version 17.26
    Suppression page OTA pour les routeurs non connectés à Internet 
  - Version 17.27
   Réduction de 10k à 4k octets la taille du buffer pour le Linky. Cela est suffisant et on gagne 6k de mémoire
    Amélioration du code pour Source Enphase proposée par rdsoft30 6/07/26
  - Version 17.28 retiré
  - Version 17.29
    Affichage de la raison du dernier reset pour les 2 coeurs à la nouvelle mise en route
    Nouvelles améliorations du code pour les Sources Enphase
  - Version 17.30
    Affichage de la raison du dernier reset suivant méthode recommandée
    Choix rotation écran OLED
  - Version 17.31
    Limite à 100% ouverture forcée
    Relance recherche de l'heure si non valide
  - Version 18.00
    Terminal série via Websocket
 


  Les détails sont disponibles sur / Details are available here:
  https://f1atb.fr  Section Domotique / Home Automation

  
  F1ATB Decembre 2026

  GNU Affero General Public License (AGPL) / AGPL-3.0-or-later

  Arduino IDE 2.3.11
  Espressif ESP V3.3.12
  Compilation avec Partition Scheme : custom 


*/