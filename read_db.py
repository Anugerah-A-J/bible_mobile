import sys
import PySide6.QtSql
import PySide6.QtWidgets

app = PySide6.QtWidgets.QApplication([])

db = PySide6.QtSql.QSqlDatabase.addDatabase("QSQLITE")
db.setDatabaseName("db/bsb.db")
ok = db.open()
if not ok:
    sys.exit()
bsb = PySide6.QtSql.QSqlQueryModel()
tbesh = PySide6.QtSql.QSqlQueryModel()
tbesg = PySide6.QtSql.QSqlQueryModel()
bsb.setQuery("SELECT * FROM bsb")
tbesh.setQuery("SELECT * FROM tbesh")
tbesg.setQuery("SELECT * FROM tbesg")

bsb_view = PySide6.QtWidgets.QTableView()
bsb_view.setModel(bsb)
tbesh_view = PySide6.QtWidgets.QTableView()
tbesh_view.setModel(tbesh)
tbesg_view = PySide6.QtWidgets.QTableView()
tbesg_view.setModel(tbesg)
tab_widget = PySide6.QtWidgets.QTabWidget()
tab_widget.addTab(bsb_view, "bsb")
tab_widget.addTab(tbesh_view, "tbesh")
tab_widget.addTab(tbesg_view, "tbesg")
tab_widget.show()

sys.exit(app.exec())
