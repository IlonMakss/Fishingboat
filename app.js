const ctx = document.getElementById('distanceChart').getContext('2d');
const chart = new Chart(ctx, {
    type: 'line',
    data: {
        labels: [],
        datasets: [{
            label: 'Расстояние (см)',
            data: [],
            borderColor: 'rgb(75, 192, 192)',
            tension: 0.1,
            fill: false,
            pointRadius: 2
        }]
    },
    options: {
        responsive: true,
        maintainAspectRatio: false,
        scales: {
            y: {
                beginAtZero: true,
                title: {
                    display: true,
                    text: 'Расстояние (см)'
                }
            },
            x: {
                title: {
                    display: true,
                    text: 'Время'
                }
            }
        }
    }
});

// Состояние приложения
let isPaused = false;
let dataPoints = [];
const maxDataPoints = 100; // Максимальное количество точек на графике

// Элементы интерфейса
const pauseBtn = document.getElementById('pauseBtn');
const resetBtn = document.getElementById('resetBtn');
const currentDistanceEl = document.getElementById('currentDistance');
const minDistanceEl = document.getElementById('minDistance');
const maxDistanceEl = document.getElementById('maxDistance');
const averageDistanceEl = document.getElementById('averageDistance');

// Обработчики событий
pauseBtn.addEventListener('click', () => {
    isPaused = !isPaused;
    pauseBtn.textContent = isPaused ? 'Продолжить' : 'Пауза';
});

resetBtn.addEventListener('click', () => {
    dataPoints = [];
    updateChart();
    updateInfoPanel(0);
});

// Функция добавления новой точки данных
function addDataPoint(distance) {
    if (isPaused) return;

    const timestamp = new Date().toLocaleTimeString();

    // Добавляем новую точку
    dataPoints.push({
        x: timestamp,
        y: distance
    });

    // Удаляем старые точки, если превышен лимит
    if (dataPoints.length > maxDataPoints) {
        dataPoints.shift();
    }

    // Обновляем график и информационную панель
    updateChart();
    updateInfoPanel(distance);
}

// Функция обновления графика
function updateChart() {
    chart.data.labels = dataPoints.map(point => point.x);
    chart.data.datasets[0].data = dataPoints.map(point => point.y);
    chart.update();
}

// Функция обновления информационной панели
function updateInfoPanel(currentDistance) {
    currentDistanceEl.textContent = currentDistance.toFixed(1);

    if (dataPoints.length > 0) {
        const distances = dataPoints.map(point => point.y);
        const min = Math.min(...distances);
        const max = Math.max(...distances);
        const avg = distances.reduce((a, b) => a + b, 0) / distances.length;

        minDistanceEl.textContent = min.toFixed(1);
        maxDistanceEl.textContent = max.toFixed(1);
        averageDistanceEl.textContent = avg.toFixed(1);
    }
}

// Эмуляция данных для демонстрации (замените на реальное подключение к ESP8266)


// Реальное подключение к ESP8266 (раскомментируйте и настройте под ваш сервер)

async function fetchData() {
    try {
        const response = await fetch('http://IP_ESP8266/distance');
        const data = await response.json();
        addDataPoint(data.distance);
    } catch (error) {
        console.error('Ошибка получения данных:', error);
    }
}

setInterval(fetchData, 1000);
