
const searchButton = document.getElementById("searchButton");
const searchInput = document.getElementById("searchInput");
const resetButton = document.getElementById("resetButton");
const serviceCards = document.querySelectorAll(".service-card");
const searchMessage = document.getElementById("searchMessage");

async function searchServices() {
    const search = searchInput.value.trim();

    try {
        const response = await fetch(
            "http://127.0.0.1:8080/api/services?q=" +
            encodeURIComponent(search)
        );

        const services = await response.json();
        let found = 0;

        serviceCards.forEach(card => {
            const name = card.querySelector("h3").textContent;

            const match = services.some(
                service => service.toLowerCase() === name.toLowerCase()
            );

            card.style.display = match ? "block" : "none";

            if (match) found++;
        });

        searchMessage.textContent = found
            ? found + " service(s) found!"
            : "No matching services found!";

    } catch (error) {
        searchMessage.textContent =
            "Cannot connect to the backend. Start server.exe first.";
    }
}

searchButton.addEventListener("click", searchServices);

resetButton.addEventListener("click", () => {
    searchInput.value = "";
    searchServices();
});
