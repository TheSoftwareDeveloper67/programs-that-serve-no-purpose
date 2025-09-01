let message = 'GOOD';
let point = 1;
let img = 'téléchargé.jpg'; // your image file path
let text = "Un texte est une série orale ou écrite de mots perçus comme constituant un ensemble cohérent, porteur de sens et utilisant les structures propres à une langue (conjugaisons, construction et association des phrases…)[1]. Un texte n'a pas de longueur déterminée sauf dans le cas de poèmes à forme fixe comme le sonnet ou le haïku."
function display() {
    document.getElementById("header").textContent = message;
    document.getElementById("thumbs_up").src = img;
    document.getElementById("lorem").textContent = text
}
function goback(){
    document.getElementById("lorem").textContent = 'Lorem ipsum, dolor sit amet consectetur adipisicing elit. Doloribus magnam iusto molestiae expedita pariatur qui consectetur sapiente maxime asperiores minus, error consequuntur vero quod veritatis in aut porro tempora cumque?'
    document.getElementById("header").textContent = '';
    document.getElementById("thumbs_up").src = '';
}
