/*
 * class GameEngine : public QGraphicsView {
    Q_OBJECT

public:
    GameEngine(QWidget *parent = nullptr);
    ~GameEngine();

    void startGame();
    void pauseGame();
    void resumeGame();
    void endGame();

protected:
    void keyPressEvent(QKeyEvent *event) override;
    void keyReleaseEvent(QKeyEvent *event) override;

private slots:
    void updateGame();
    void checkCollisions();

private:
    QGraphicsScene *scene;
    QTimer gameTimer;
    Character *player1;
    Character *player2;

    // Game state
    int roundTime;
    int currentRound;
    bool isPaused;

    // UI elements
    QGraphicsTextItem *timeDisplay;
    QGraphicsRectItem *player1HealthBar;
    QGraphicsRectItem *player2HealthBar;

    void setupScene();
    void createPlayers();
    void setupUI();
    void updateUI();
    void handleInput();
};
*/
