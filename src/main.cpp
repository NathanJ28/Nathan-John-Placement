#include <QAbstractItemView>
#include <QApplication>
#include <QHeaderView>
#include <QLabel>
#include <QLineEdit>
#include <QObject>
#include <QPushButton>
#include <QString>
#include <QStringList>
#include <QTableWidget>
#include <QTableWidgetItem>
#include <QVBoxLayout>
#include <QWidget>
#include "Tournament.h"
#include <QTabWidget>
#include <algorithm>
#include <QFile>
#include <QTextStream>
int main(int argc, char *argv[])
{
    WinDrawLossRule rule;
    Tournament tournament(rule);
    QApplication app(argc, argv);
    QWidget window;
    window.setWindowTitle("Tournament Manager");

    QVBoxLayout layout(&window);
    QTabWidget tabs;
    QWidget managementTab;
    QWidget standingsTab;
    QVBoxLayout managementLayout(&managementTab);
    QVBoxLayout standingsLayout(&standingsTab);
    layout.addWidget(&tabs);
    std::vector<Team> sortedTeams;

    QLabel title("Register a Team");
    QLineEdit teamInput;
    teamInput.setPlaceholderText("Enter team name");
    QPushButton addButton("Add Team");
    QPushButton exitButton("Exit");
    QPushButton deleteButton("Delete Team");
    QPushButton saveButton("Save Teams");
    QPushButton loadButton("Load Teams");
    QLabel message("");
    managementLayout.addWidget(&loadButton);
    QTableWidget table(0, 1);
    table.setHorizontalHeaderLabels({"Team"});
    table.horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
    table.setEditTriggers(QAbstractItemView::NoEditTriggers);
    managementLayout.addWidget(&title);
    managementLayout.addWidget(&teamInput);
    managementLayout.addWidget(&addButton);
    managementLayout.addWidget(&deleteButton);
    managementLayout.addWidget(&saveButton);
    managementLayout.addWidget(&message);
    managementLayout.addWidget(&table);
    managementLayout.addWidget(&exitButton);
    table.setSelectionBehavior(QAbstractItemView::SelectRows);
    table.setSelectionMode(QAbstractItemView::SingleSelection);
    QTableWidget standingsTable(0, 5);
    standingsTable.setHorizontalHeaderLabels({
        "Placement",
        "Team",
        "W",
        "L",
        "W/L Ratio"
    });
    standingsLayout.addWidget(&standingsTable);
    tabs.addTab(&managementTab, "Teams");
    tabs.addTab(&standingsTab, "Standings");
    auto saveTeams = [&]()
    {
        QFile file("teams.txt");

        if (file.open(QIODevice::WriteOnly | QIODevice::Text))
        {
            QTextStream out(&file);

            const auto &teams = tournament.getTeams();

            for (const Team &team : teams)
            {
                out << QString::fromStdString(team.getName()) << "\n";
            }

            file.close();

            message.setText("Teams saved.");
            message.setStyleSheet("color: green;");
        }
    };
    auto refreshTables = [&]()
    {
        const auto &teams = tournament.getTeams();

        // Update Teams table
        table.setRowCount(static_cast<int>(teams.size()));

        for (int i = 0; i < static_cast<int>(teams.size()); i++)
        {
            table.setItem(
                i,
                0,
                new QTableWidgetItem(
                    QString::fromStdString(teams[i].getName())));   
        }
        sortedTeams = teams;
        std::sort(sortedTeams.begin(), sortedTeams.end(),
                  [](const Team &a, const Team &b)
                  {
                      double ratioA =
                          a.getLosses() == 0
                              ? a.getWins()
                              : static_cast<double>(a.getWins()) / a.getLosses();

                      double ratioB =
                          b.getLosses() == 0
                              ? b.getWins()
                              : static_cast<double>(b.getWins()) / b.getLosses();

                      return ratioA > ratioB;
                  });
        standingsTable.setRowCount(
            static_cast<int>(sortedTeams.size()));
            for (int i = 0; i < static_cast<int>(sortedTeams.size()); i++)
            {
                const Team &team = sortedTeams[i];

                QString ratioText =
                    team.getLosses() == 0
                        ? "Perfect"
                        : QString::number(
                              static_cast<double>(team.getWins()) /
                                  team.getLosses(),
                              'f',
                              2);

                standingsTable.setItem(
                    i, 0,
                    new QTableWidgetItem(QString::number(i + 1)));

                standingsTable.setItem(
                    i, 1,
                    new QTableWidgetItem(
                        QString::fromStdString(team.getName())));

                standingsTable.setItem(
                    i, 2,
                    new QTableWidgetItem(
                        QString::number(team.getWins())));

                standingsTable.setItem(
                    i, 3,
                    new QTableWidgetItem(
                        QString::number(team.getLosses())));

                standingsTable.setItem(
                    i, 4,
                    new QTableWidgetItem(ratioText));
            }
    };
    auto loadTeams = [&]()
    {
        QFile file("teams.txt");

        if (!file.open(QIODevice::ReadOnly | QIODevice::Text))
            return;

        QTextStream in(&file);

        while (!in.atEnd())
        {
            QString teamName = in.readLine().trimmed();

            if (teamName.isEmpty())
                continue;

            try
            {
                tournament.registerTeam(teamName.toStdString());
            }
            catch (const std::exception &)
            {
                message.setText("Error: Team Already Exists");
                message.setStyleSheet("color: red;");
            }
        }
        refreshTables();
        message.setText("Teams loaded.");
        message.setStyleSheet("color: green;");
    };
    auto updateStandings = [&]() {
        try {
            QString name = teamInput.text().trimmed();

            tournament.registerTeam(name.toStdString());
            const auto &teams = tournament.getTeams();
            sortedTeams = teams;
            std::sort(sortedTeams.begin(), sortedTeams.end(),
                      [](const Team &a, const Team &b)
                      {
                          double ratioA =
                              a.getLosses() == 0
                                  ? a.getWins()
                                  : static_cast<double>(a.getWins()) / a.getLosses();

                          double ratioB =
                              b.getLosses() == 0
                                  ? b.getWins()
                                  : static_cast<double>(b.getWins()) / b.getLosses();

                          if (ratioA != ratioB)
                              return ratioA > ratioB;

                          return a.getWins() > b.getWins();

                      });

            table.setRowCount(static_cast<int>(teams.size()));
            for (int i = 0; i < static_cast<int>(teams.size()); i++)
            {
                table.setItem(
                    i,
                    0,
                    new QTableWidgetItem(
                        QString::fromStdString(teams[i].getName())));
            }

            standingsTable.setRowCount(
            static_cast<int>(sortedTeams.size()));

            for (int i = 0; i < static_cast<int>(sortedTeams.size()); i++)
            {
                const Team &team = sortedTeams[i];

                QString ratioText =
                    team.getLosses() == 0
                        ? "Perfect"
                        : QString::number(
                              static_cast<double>(team.getWins()) /
                                  team.getLosses(),
                              'f',
                              2);

                standingsTable.setItem(
                    i, 0,
                    new QTableWidgetItem(QString::number(i + 1)));

                standingsTable.setItem(
                    i, 1,
                    new QTableWidgetItem(
                        QString::fromStdString(team.getName())));

                standingsTable.setItem(
                    i, 2,
                    new QTableWidgetItem(
                        QString::number(team.getWins())));

                standingsTable.setItem(
                    i, 3,
                    new QTableWidgetItem(
                        QString::number(team.getLosses())));

                standingsTable.setItem(
                    i, 4,
                    new QTableWidgetItem(ratioText));
            }
            message.setText("Team added: " + name);
            message.setStyleSheet("color: green;");
            teamInput.clear();

        } catch (const std::exception &error) {
            message.setText(QString::fromUtf8(error.what()));
            message.setStyleSheet("color: red;");
        }
    };
    QObject::connect(&addButton, &QPushButton::clicked, updateStandings);
    QObject::connect(&teamInput, &QLineEdit::returnPressed, updateStandings);
    QObject::connect(&exitButton, &QPushButton::clicked, &app, &QApplication::quit);
    QObject::connect(&loadButton,&QPushButton::clicked,loadTeams);
    QObject::connect(&saveButton,&QPushButton::clicked,saveTeams);
    QObject::connect(&deleteButton, &QPushButton::clicked,[&]() {
         try
             {
                 int row = table.currentRow();
             if (row < 0)
                         {
                             message.setText("Select a team first.");
                             return;
                         }

                         QTableWidgetItem *item = table.item(row, 0);

                             if (!item)
                             {
                                 message.setText("Invalid team selected.");
                                 return;
                             }

                             QString teamName = item->text();

                             tournament.removeTeam(teamName.toStdString());

                             refreshTables();

                             message.setText("Team deleted.");
                             message.setStyleSheet("color: green;");
                         }
                         catch (const std::exception &error)
                         {
                             message.setText(QString::fromUtf8(error.what()));
                             message.setStyleSheet("color: red;");
                         }
                     });
    window.resize(600, 400);
    window.show();

    return app.exec();
}
